#pragma once

#include <atomic>
#include <deque>
#include <functional>
#include <mutex>
#include <set>
#include <string>
#include <thread>

#include "input/source/socket_protocol.h"

namespace unideskinput {

struct SocketInputConfig {
  bool enabled = true;
  bool enable_tcp = true;
  // When enable_tcp is true, 0 binds an OS-assigned ephemeral loopback port.
  int port = 27182;
  std::string unix_socket_path;
};

// Applies environment overrides on top of persisted settings:
//   UNIDESK_SOCKET_ENABLE ("0" or "1")
//   UNIDESK_SOCKET_PORT   ("0".."65535", "0" disables TCP)
//   UNIDESK_SOCKET_PATH   (AF_UNIX socket path; empty disables UNIX socket)
SocketInputConfig ResolveSocketInputConfig(bool settings_enabled,
    int settings_port, const std::string& settings_path);

// Pure C++20/POSIX loopback TCP + optional AF_UNIX NDJSON input source.
// Network I/O runs on a dedicated background thread; input events are buffered
// and drained on the main thread via DrainPendingCommands().
class SocketInputSource {
 public:
  using ActivityCallback = std::function<void(bool active)>;
  using CommandHandler = std::function<void(const SocketCommand& command)>;

  SocketInputSource() = default;
  ~SocketInputSource();

  SocketInputSource(const SocketInputSource&) = delete;
  SocketInputSource& operator=(const SocketInputSource&) = delete;

  void SetActivityCallback(ActivityCallback callback);
  bool Start(const SocketInputConfig& config);
  void Stop();

  bool IsRunning() const {
    return running_.load(std::memory_order_acquire);
  }
  int GetBoundPort() const {
    return bound_port_.load(std::memory_order_acquire);
  }
  std::string GetBoundUnixPath() const;
  bool HasActiveClient() const {
    return client_active_.load(std::memory_order_acquire);
  }

  void UpdateRuntimeSnapshot(const SocketRuntimeSnapshot& snapshot);
  SocketRuntimeSnapshot GetRuntimeSnapshot() const;

  void DrainPendingCommands(const CommandHandler& handler);

 private:
  void RunLoop();
  void AcceptOnListener(int listen_fd, bool is_tcp);
  void ReplaceClient(int new_fd);
  void CloseClientLocked();
  void ReleaseHeldInputsLocked();
  void ReadFromClient();
  void FlushClientWrites();
  void ProcessLine(std::string_view line);
  void EnqueueCommand(const SocketCommand& command);
  void EnqueueResponse(const std::string& json_line);
  void SetClientActive(bool active);
  void CloseListeners();

  int tcp_listen_fd_ = -1;
  int unix_listen_fd_ = -1;
  int client_fd_ = -1;
  std::string bound_unix_path_;
  mutable std::mutex path_mutex_;

  std::string rx_buffer_;
  std::string tx_buffer_;
  bool discard_until_newline_ = false;

  std::set<KeyCode> held_keys_;
  std::set<int> held_buttons_;

  mutable std::mutex queue_mutex_;
  std::deque<SocketCommand> pending_commands_;

  mutable std::mutex snapshot_mutex_;
  SocketRuntimeSnapshot snapshot_;

  mutable std::mutex callback_mutex_;
  ActivityCallback activity_callback_;

  std::atomic<bool> stop_requested_{false};
  std::atomic<bool> running_{false};
  std::atomic<bool> client_active_{false};
  std::atomic<int> bound_port_{0};
  std::thread worker_thread_;
};

}  // namespace unideskinput
