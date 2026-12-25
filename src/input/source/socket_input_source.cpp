#include "input/source/socket_input_source.h"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <vector>

namespace unideskinput {

namespace {

static constexpr int kPollTimeoutMs = 20;
static constexpr size_t kMaxTxBufferBytes = 256 * 1024;
static constexpr size_t kMaxQueuedCommands = 65536;
static constexpr size_t kReadChunkBytes = 4096;

void ConfigureSocketFd(int fd, bool is_tcp) {
  int flags = fcntl(fd, F_GETFL, 0);
  if (flags >= 0) {
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
  }
  int fd_flags = fcntl(fd, F_GETFD, 0);
  if (fd_flags >= 0) {
    fcntl(fd, F_SETFD, fd_flags | FD_CLOEXEC);
  }
#ifdef SO_NOSIGPIPE
  int one = 1;
  setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one));
#endif
  if (is_tcp) {
    int nodelay = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &nodelay, sizeof(nodelay));
  }
}

int CreateTcpListener(int port, int* out_bound_port) {
  if (port < 0 || port > 65535) {
    return -1;
  }
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    return -1;
  }

  int reuse = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
  ConfigureSocketFd(fd, false);

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = htons(static_cast<uint16_t>(port));

  if (bind(fd, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) != 0) {
    close(fd);
    return -1;
  }
  if (listen(fd, 4) != 0) {
    close(fd);
    return -1;
  }

  sockaddr_in bound{};
  socklen_t bound_len = sizeof(bound);
  if (getsockname(fd, reinterpret_cast<sockaddr*>(&bound), &bound_len) != 0) {
    close(fd);
    return -1;
  }
  if (out_bound_port != nullptr) {
    *out_bound_port = static_cast<int>(ntohs(bound.sin_port));
  }
  return fd;
}

int CreateUnixListener(const std::string& path) {
  sockaddr_un addr{};
  if (path.empty() || path.size() >= sizeof(addr.sun_path)) {
    return -1;
  }

  int fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (fd < 0) {
    return -1;
  }
  ConfigureSocketFd(fd, false);

  unlink(path.c_str());

  addr.sun_family = AF_UNIX;
  std::memcpy(addr.sun_path, path.c_str(), path.size() + 1);

  if (bind(fd, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) != 0) {
    close(fd);
    return -1;
  }
  chmod(path.c_str(), 0600);
  if (listen(fd, 4) != 0) {
    close(fd);
    unlink(path.c_str());
    return -1;
  }
  return fd;
}

bool ParsePortEnv(const char* value, int* out_port) {
  if (value == nullptr || value[0] == '\0') {
    return false;
  }
  errno = 0;
  char* end_ptr = nullptr;
  long parsed = std::strtol(value, &end_ptr, 10);
  if (errno == ERANGE || end_ptr == value || *end_ptr != '\0') {
    return false;
  }
  if (parsed < 0 || parsed > 65535) {
    return false;
  }
  *out_port = static_cast<int>(parsed);
  return true;
}

}  // namespace

SocketInputConfig ResolveSocketInputConfig(bool settings_enabled,
    int settings_port, const std::string& settings_path) {
  SocketInputConfig config;
  config.enabled = settings_enabled;
  config.port = (settings_port >= 0 && settings_port <= 65535) ? settings_port : 27182;
  config.enable_tcp = config.port > 0;
  config.unix_socket_path = settings_path;

  if (const char* env_enable = std::getenv("UNIDESK_SOCKET_ENABLE")) {
    if (std::strcmp(env_enable, "0") == 0) {
      config.enabled = false;
    } else if (std::strcmp(env_enable, "1") == 0) {
      config.enabled = true;
    }
  }

  if (const char* env_port = std::getenv("UNIDESK_SOCKET_PORT")) {
    int parsed_port = 0;
    if (ParsePortEnv(env_port, &parsed_port)) {
      config.port = parsed_port;
      config.enable_tcp = parsed_port > 0;
    }
  }

  if (const char* env_path = std::getenv("UNIDESK_SOCKET_PATH")) {
    config.unix_socket_path = env_path;
  }

  return config;
}

SocketInputSource::~SocketInputSource() {
  Stop();
}

void SocketInputSource::SetActivityCallback(ActivityCallback callback) {
  std::lock_guard<std::mutex> lock(callback_mutex_);
  activity_callback_ = std::move(callback);
}

bool SocketInputSource::Start(const SocketInputConfig& config) {
  Stop();

  if (!config.enabled) {
    return false;
  }

  int bound_port = 0;
  if (config.enable_tcp) {
    tcp_listen_fd_ = CreateTcpListener(config.port, &bound_port);
  }

  if (!config.unix_socket_path.empty()) {
    unix_listen_fd_ = CreateUnixListener(config.unix_socket_path);
    if (unix_listen_fd_ >= 0) {
      std::lock_guard<std::mutex> lock(path_mutex_);
      bound_unix_path_ = config.unix_socket_path;
    }
  }

  if (tcp_listen_fd_ < 0 && unix_listen_fd_ < 0) {
    CloseListeners();
    return false;
  }

  bound_port_.store(bound_port, std::memory_order_release);
  stop_requested_.store(false, std::memory_order_release);
  running_.store(true, std::memory_order_release);
  worker_thread_ = std::thread(&SocketInputSource::RunLoop, this);
  return true;
}

void SocketInputSource::Stop() {
  stop_requested_.store(true, std::memory_order_release);
  if (worker_thread_.joinable()) {
    worker_thread_.join();
  }
  CloseClientLocked();
  CloseListeners();
  bound_port_.store(0, std::memory_order_release);
  running_.store(false, std::memory_order_release);
  SetClientActive(false);
}

std::string SocketInputSource::GetBoundUnixPath() const {
  std::lock_guard<std::mutex> lock(path_mutex_);
  return bound_unix_path_;
}

void SocketInputSource::UpdateRuntimeSnapshot(const SocketRuntimeSnapshot& snapshot) {
  std::lock_guard<std::mutex> lock(snapshot_mutex_);
  snapshot_ = snapshot;
}

SocketRuntimeSnapshot SocketInputSource::GetRuntimeSnapshot() const {
  std::lock_guard<std::mutex> lock(snapshot_mutex_);
  return snapshot_;
}

void SocketInputSource::DrainPendingCommands(const CommandHandler& handler) {
  if (!handler) {
    return;
  }
  std::deque<SocketCommand> local_queue;
  {
    std::lock_guard<std::mutex> lock(queue_mutex_);
    if (pending_commands_.empty()) {
      return;
    }
    local_queue.swap(pending_commands_);
  }
  for (const SocketCommand& command : local_queue) {
    handler(command);
  }
}

void SocketInputSource::RunLoop() {
  while (!stop_requested_.load(std::memory_order_acquire)) {
    std::vector<pollfd> fds;
    fds.reserve(3);

    size_t tcp_index = std::numeric_limits<size_t>::max();
    size_t unix_index = std::numeric_limits<size_t>::max();
    size_t client_index = std::numeric_limits<size_t>::max();

    if (tcp_listen_fd_ >= 0) {
      tcp_index = fds.size();
      fds.push_back({tcp_listen_fd_, POLLIN, 0});
    }
    if (unix_listen_fd_ >= 0) {
      unix_index = fds.size();
      fds.push_back({unix_listen_fd_, POLLIN, 0});
    }
    if (client_fd_ >= 0) {
      short events = POLLIN;
      if (!tx_buffer_.empty()) {
        events |= POLLOUT;
      }
      client_index = fds.size();
      fds.push_back({client_fd_, events, 0});
    }

    if (fds.empty()) {
      break;
    }

    int ready = poll(fds.data(), static_cast<nfds_t>(fds.size()), kPollTimeoutMs);
    if (ready < 0) {
      if (errno == EINTR) {
        continue;
      }
      break;
    }
    if (ready == 0) {
      continue;
    }

    if (tcp_index != std::numeric_limits<size_t>::max() &&
        (fds[tcp_index].revents & POLLIN) != 0) {
      AcceptOnListener(tcp_listen_fd_, true);
    }
    if (unix_index != std::numeric_limits<size_t>::max() &&
        (fds[unix_index].revents & POLLIN) != 0) {
      AcceptOnListener(unix_listen_fd_, false);
    }
    if (client_index != std::numeric_limits<size_t>::max() && client_fd_ >= 0) {
      const short revents = fds[client_index].revents;
      if ((revents & (POLLERR | POLLNVAL)) != 0) {
        CloseClientLocked();
        SetClientActive(false);
      } else {
        if ((revents & (POLLIN | POLLHUP)) != 0) {
          ReadFromClient();
        }
        if (client_fd_ >= 0 && !tx_buffer_.empty() &&
            (revents & POLLOUT) != 0) {
          FlushClientWrites();
        }
      }
    }
  }
}

void SocketInputSource::AcceptOnListener(int listen_fd, bool is_tcp) {
  while (true) {
    int new_fd = accept(listen_fd, nullptr, nullptr);
    if (new_fd < 0) {
      if (errno == EAGAIN || errno == EWOULDBLOCK) {
        break;
      }
      if (errno == EINTR) {
        continue;
      }
      break;
    }
    ConfigureSocketFd(new_fd, is_tcp);
    ReplaceClient(new_fd);
  }
}

void SocketInputSource::ReplaceClient(int new_fd) {
  if (client_fd_ >= 0) {
    CloseClientLocked();
  }
  client_fd_ = new_fd;
  rx_buffer_.clear();
  tx_buffer_.clear();
  discard_until_newline_ = false;
  SetClientActive(true);
}

void SocketInputSource::CloseClientLocked() {
  ReleaseHeldInputsLocked();
  if (client_fd_ >= 0) {
    close(client_fd_);
    client_fd_ = -1;
  }
  rx_buffer_.clear();
  tx_buffer_.clear();
  discard_until_newline_ = false;
}

void SocketInputSource::ReleaseHeldInputsLocked() {
  if (held_keys_.empty() && held_buttons_.empty()) {
    return;
  }
  std::lock_guard<std::mutex> lock(queue_mutex_);
  for (KeyCode key : held_keys_) {
    SocketCommand release;
    release.type = SocketCommandType::Key;
    release.keycode = key;
    release.pressed = false;
    release.ack = false;
    pending_commands_.push_back(release);
  }
  held_keys_.clear();
  for (int button : held_buttons_) {
    SocketCommand release;
    release.type = SocketCommandType::MouseButton;
    release.button = button;
    release.pressed = false;
    release.ack = false;
    pending_commands_.push_back(release);
  }
  held_buttons_.clear();
}

void SocketInputSource::ReadFromClient() {
  char buf[kReadChunkBytes];
  while (client_fd_ >= 0) {
    ssize_t n = recv(client_fd_, buf, sizeof(buf), 0);
    if (n > 0) {
      size_t offset = 0;
      const size_t total = static_cast<size_t>(n);
      while (offset < total && client_fd_ >= 0) {
        const char* nl = static_cast<const char*>(
            std::memchr(buf + offset, '\n', total - offset));
        if (discard_until_newline_) {
          if (nl == nullptr) {
            offset = total;
          } else {
            offset = static_cast<size_t>(nl - buf) + 1;
            discard_until_newline_ = false;
          }
          continue;
        }

        if (nl == nullptr) {
          const size_t remaining = total - offset;
          if (rx_buffer_.size() + remaining > kMaxSocketLineBytes) {
            rx_buffer_.clear();
            discard_until_newline_ = true;
            EnqueueResponse(FormatSocketErrorResponse("line exceeds maximum length"));
          } else {
            rx_buffer_.append(buf + offset, remaining);
          }
          offset = total;
        } else {
          const size_t chunk_len = static_cast<size_t>(nl - (buf + offset));
          if (rx_buffer_.size() + chunk_len > kMaxSocketLineBytes) {
            rx_buffer_.clear();
            EnqueueResponse(FormatSocketErrorResponse("line exceeds maximum length"));
          } else {
            rx_buffer_.append(buf + offset, chunk_len);
            if (!rx_buffer_.empty()) {
              ProcessLine(rx_buffer_);
            }
            rx_buffer_.clear();
          }
          offset += chunk_len + 1;
        }
      }
      if (client_fd_ >= 0 && !tx_buffer_.empty()) {
        FlushClientWrites();
      }
    } else if (n == 0) {
      CloseClientLocked();
      SetClientActive(false);
      return;
    } else {
      if (errno == EAGAIN || errno == EWOULDBLOCK) {
        return;
      }
      if (errno == EINTR) {
        continue;
      }
      CloseClientLocked();
      SetClientActive(false);
      return;
    }
  }
}

void SocketInputSource::FlushClientWrites() {
  while (client_fd_ >= 0 && !tx_buffer_.empty()) {
    int flags = 0;
#ifdef MSG_NOSIGNAL
    flags |= MSG_NOSIGNAL;
#endif
    ssize_t sent = send(client_fd_, tx_buffer_.data(), tx_buffer_.size(), flags);
    if (sent > 0) {
      tx_buffer_.erase(0, static_cast<size_t>(sent));
    } else if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
      return;
    } else if (sent < 0 && errno == EINTR) {
      continue;
    } else {
      CloseClientLocked();
      SetClientActive(false);
      return;
    }
  }
}

void SocketInputSource::ProcessLine(std::string_view line) {
  while (!line.empty() && line.back() == '\r') {
    line.remove_suffix(1);
  }
  if (line.empty()) {
    return;
  }

  SocketCommand command;
  std::string error;
  if (!ParseSocketCommand(line, &command, &error)) {
    EnqueueResponse(FormatSocketErrorResponse(
        error, command.has_id, command.id_is_string, command.id));
    return;
  }

  switch (command.type) {
    case SocketCommandType::Ping:
      EnqueueResponse(FormatSocketPingResponse(command));
      return;

    case SocketCommandType::Info: {
      SocketRuntimeSnapshot snapshot = GetRuntimeSnapshot();
      EnqueueResponse(FormatSocketInfoResponse(command, snapshot));
      return;
    }

    case SocketCommandType::ReleaseAll:
      ReleaseHeldInputsLocked();
      if (command.ack) {
        EnqueueResponse(FormatSocketAckResponse(command));
      }
      return;

    case SocketCommandType::Key:
      if (command.pressed) {
        held_keys_.insert(command.keycode);
      } else {
        held_keys_.erase(command.keycode);
      }
      EnqueueCommand(command);
      if (command.ack) {
        EnqueueResponse(FormatSocketAckResponse(command));
      }
      return;

    case SocketCommandType::MouseButton:
      if (command.pressed) {
        held_buttons_.insert(command.button);
      } else {
        held_buttons_.erase(command.button);
      }
      EnqueueCommand(command);
      if (command.ack) {
        EnqueueResponse(FormatSocketAckResponse(command));
      }
      return;

    case SocketCommandType::MouseMoveAbs:
    case SocketCommandType::MouseMoveDelta:
    case SocketCommandType::MouseScroll:
      EnqueueCommand(command);
      if (command.ack) {
        EnqueueResponse(FormatSocketAckResponse(command));
      }
      return;
  }
}

void SocketInputSource::EnqueueCommand(const SocketCommand& command) {
  std::lock_guard<std::mutex> lock(queue_mutex_);
  if (pending_commands_.size() >= kMaxQueuedCommands) {
    return;
  }
  pending_commands_.push_back(command);
}

void SocketInputSource::EnqueueResponse(const std::string& json_line) {
  if (client_fd_ < 0) {
    return;
  }
  if (tx_buffer_.size() + json_line.size() + 1 > kMaxTxBufferBytes) {
    CloseClientLocked();
    SetClientActive(false);
    return;
  }
  tx_buffer_.append(json_line);
  tx_buffer_.push_back('\n');
}

void SocketInputSource::SetClientActive(bool active) {
  bool previous = client_active_.exchange(active, std::memory_order_acq_rel);
  if (previous == active) {
    return;
  }
  ActivityCallback cb;
  {
    std::lock_guard<std::mutex> lock(callback_mutex_);
    cb = activity_callback_;
  }
  if (cb) {
    cb(active);
  }
}

void SocketInputSource::CloseListeners() {
  if (tcp_listen_fd_ >= 0) {
    close(tcp_listen_fd_);
    tcp_listen_fd_ = -1;
  }
  if (unix_listen_fd_ >= 0) {
    close(unix_listen_fd_);
    unix_listen_fd_ = -1;
  }
  std::string path_to_unlink;
  {
    std::lock_guard<std::mutex> lock(path_mutex_);
    path_to_unlink.swap(bound_unix_path_);
  }
  if (!path_to_unlink.empty()) {
    unlink(path_to_unlink.c_str());
  }
}

}  // namespace unideskinput
