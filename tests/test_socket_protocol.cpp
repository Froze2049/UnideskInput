#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "input/source/socket_input_source.h"
#include "input/source/socket_protocol.h"

using namespace unideskinput;

namespace {

int g_failures = 0;

void Expect(bool condition, const char* expr, int line) {
  if (!condition) {
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
    g_failures++;
  }
}

#define EXPECT_TRUE(cond) Expect((cond), #cond, __LINE__)
#define EXPECT_FALSE(cond) Expect(!(cond), "!(" #cond ")", __LINE__)
#define EXPECT_NEAR(a, b, eps) Expect(std::fabs((a) - (b)) <= (eps), #a " ~= " #b, __LINE__)

int ConnectLoopback(int port) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    return -1;
  }
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = htons(static_cast<uint16_t>(port));
  if (connect(fd, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) != 0) {
    close(fd);
    return -1;
  }
  return fd;
}

bool SendAll(int fd, std::string_view data) {
  size_t sent_total = 0;
  while (sent_total < data.size()) {
    ssize_t n = send(fd, data.data() + sent_total, data.size() - sent_total, 0);
    if (n <= 0) {
      return false;
    }
    sent_total += static_cast<size_t>(n);
  }
  return true;
}

bool RecvLine(int fd, std::string* out, int timeout_ms = 1000) {
  out->clear();
  auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms);
  while (std::chrono::steady_clock::now() < deadline) {
    pollfd pfd{fd, POLLIN, 0};
    int ready = poll(&pfd, 1, 20);
    if (ready < 0) {
      return false;
    }
    if (ready == 0) {
      continue;
    }
    char ch = '\0';
    ssize_t n = recv(fd, &ch, 1, 0);
    if (n <= 0) {
      return false;
    }
    if (ch == '\n') {
      return true;
    }
    out->push_back(ch);
  }
  return false;
}

std::vector<SocketCommand> WaitForCommands(SocketInputSource* source,
    size_t min_count, int timeout_ms = 1000) {
  std::vector<SocketCommand> collected;
  auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms);
  while (std::chrono::steady_clock::now() < deadline) {
    source->DrainPendingCommands([&](const SocketCommand& cmd) {
      collected.push_back(cmd);
    });
    if (collected.size() >= min_count) {
      break;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  return collected;
}

void TestProtocolParsing() {
  SocketCommand cmd;
  std::string err;

  // ping with integer id
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"ping","id":42})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::Ping);
  EXPECT_TRUE(cmd.has_id && !cmd.id_is_string && cmd.id == "42");
  EXPECT_TRUE(cmd.ack);
  EXPECT_TRUE(FormatSocketPingResponse(cmd) == R"({"ok":true,"op":"ping","protocol_version":1,"id":42})");

  // info with string id and CRLF
  EXPECT_TRUE(ParseSocketCommand("{\"op\":\"info\",\"id\":\"req-\\\"1\\\"\",\"ack\":false}\r\n", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::Info);
  EXPECT_TRUE(cmd.has_id && cmd.id_is_string && cmd.id == "req-\"1\"");
  EXPECT_FALSE(cmd.ack);
  SocketRuntimeSnapshot snap{"com.example.game", 1920, 1080, false, true, 1};
  std::string info_json = FormatSocketInfoResponse(cmd, snap);
  EXPECT_TRUE(info_json ==
              R"({"ok":true,"op":"info","protocol_version":1,"bundle_id":"com.example.game","render_width":1920,"render_height":1080,"focused":false,"cursor_visible":true,"cursor_lock_state":1,"id":"req-\"1\""})");

  // key by name (case-insensitive)
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"w","pressed":true,"ack":false})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::Key);
  EXPECT_TRUE(cmd.keycode == KeyCode::W);
  EXPECT_TRUE(cmd.pressed);
  EXPECT_FALSE(cmd.ack);

  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"ESC","pressed":false})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::Escape);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"enter","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::Return);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"LeftShift","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::LeftShift);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"f12","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::F12);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"0","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::Alpha0);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"ALPHA9","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::Alpha9);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","name":"uparrow","pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::UpArrow);

  // key by numeric code
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"key","code":97,"pressed":true})", &cmd, &err));
  EXPECT_TRUE(cmd.keycode == KeyCode::A);
  EXPECT_TRUE(IsValidUnityKeyCode(1));
  EXPECT_TRUE(IsValidUnityKeyCode(329));
  EXPECT_FALSE(IsValidUnityKeyCode(0));
  EXPECT_FALSE(IsValidUnityKeyCode(330));
  EXPECT_FALSE(IsValidUnityKeyCode(-5));

  // key validation errors
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","code":0,"pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","code":330,"pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","code":97,"name":"A","pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","name":"UnknownKey","pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"key","name":"A"})", &cmd, &err));

  // mouse_move_abs coord spaces
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_move_abs","x":0.5,"y":0.25})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::MouseMoveAbs);
  EXPECT_TRUE(cmd.has_position);
  EXPECT_TRUE(cmd.coord_space == MouseCoordSpace::NormTopLeft);
  EXPECT_NEAR(cmd.x, 0.5f, 1e-5f);
  EXPECT_NEAR(cmd.y, 0.25f, 1e-5f);

  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_move_abs","x":100,"y":200,"coord":"pixel_tl"})", &cmd, &err));
  EXPECT_TRUE(cmd.coord_space == MouseCoordSpace::PixelTopLeft);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_move_abs","x":100,"y":200,"coord":"unity_bl"})", &cmd, &err));
  EXPECT_TRUE(cmd.coord_space == MouseCoordSpace::UnityBottomLeft);
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"mouse_move_abs","x":1,"y":2,"coord":"bad"})", &cmd, &err));

  // mouse_button with and without atomic position
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_button","button":0,"pressed":true,"x":0.5,"y":0.5,"coord":"norm_tl"})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::MouseButton);
  EXPECT_TRUE(cmd.button == 0 && cmd.pressed && cmd.has_position);
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_button","button":2,"pressed":false})", &cmd, &err));
  EXPECT_TRUE(cmd.button == 2 && !cmd.pressed && !cmd.has_position);
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"mouse_button","button":3,"pressed":true})", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"mouse_button","button":0,"pressed":true,"x":10})", &cmd, &err));

  // mouse_move_delta & mouse_scroll
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_move_delta","dx":12.5,"dy":-4.25})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::MouseMoveDelta);
  EXPECT_NEAR(cmd.dx, 12.5f, 1e-5f);
  EXPECT_NEAR(cmd.dy, -4.25f, 1e-5f);
  EXPECT_FALSE(cmd.apply_sensitivity);

  EXPECT_TRUE(ParseSocketCommand(R"({"op":"mouse_scroll","dx":0,"dy":1.5,"apply_sensitivity":true})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::MouseScroll);
  EXPECT_TRUE(cmd.apply_sensitivity);

  // release_all
  EXPECT_TRUE(ParseSocketCommand(R"({"op":"release_all","id":9})", &cmd, &err));
  EXPECT_TRUE(cmd.type == SocketCommandType::ReleaseAll);

  // malformed & oversized
  EXPECT_FALSE(ParseSocketCommand("", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand("[]", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"ping"} trailing)", &cmd, &err));
  EXPECT_FALSE(ParseSocketCommand(R"({"op":"does_not_exist"})", &cmd, &err));
  std::string oversized(kMaxSocketLineBytes + 1, 'a');
  EXPECT_FALSE(ParseSocketCommand(oversized, &cmd, &err));
}

void TestCoordinateConversion() {
  float ux = 0.0f;
  float uy = 0.0f;

  ConvertMouseCoordsToUnity(0.25f, 0.25f, MouseCoordSpace::NormTopLeft, 1920, 1080, &ux, &uy);
  EXPECT_NEAR(ux, 480.0f, 1e-3f);
  EXPECT_NEAR(uy, 810.0f, 1e-3f);

  ConvertMouseCoordsToUnity(300.0f, 200.0f, MouseCoordSpace::PixelTopLeft, 1920, 1080, &ux, &uy);
  EXPECT_NEAR(ux, 300.0f, 1e-3f);
  EXPECT_NEAR(uy, 880.0f, 1e-3f);

  ConvertMouseCoordsToUnity(300.0f, 200.0f, MouseCoordSpace::UnityBottomLeft, 1920, 1080, &ux, &uy);
  EXPECT_NEAR(ux, 300.0f, 1e-3f);
  EXPECT_NEAR(uy, 200.0f, 1e-3f);
}

void TestLoopbackTcpServer() {
  SocketInputSource source;
  std::atomic<int> active_events{0};
  std::atomic<int> inactive_events{0};
  source.SetActivityCallback([&](bool active) {
    if (active) {
      active_events++;
    } else {
      inactive_events++;
    }
  });

  SocketInputConfig config;
  config.enabled = true;
  config.enable_tcp = true;
  config.port = 0;

  // Verify repeated start/stop with ephemeral port.
  for (int i = 0; i < 2; i++) {
    EXPECT_TRUE(source.Start(config));
    EXPECT_TRUE(source.IsRunning());
    EXPECT_TRUE(source.GetBoundPort() > 0);
    source.Stop();
    EXPECT_FALSE(source.IsRunning());
    EXPECT_TRUE(source.GetBoundPort() == 0);
  }

  EXPECT_TRUE(source.Start(config));
  const int port = source.GetBoundPort();
  EXPECT_TRUE(port > 0);

  SocketRuntimeSnapshot snapshot;
  snapshot.bundle_id = "com.miHoYo.GenshinImpact";
  snapshot.render_width = 2560;
  snapshot.render_height = 1440;
  snapshot.focused = false;
  snapshot.cursor_visible = false;
  snapshot.cursor_lock_state = 1;
  source.UpdateRuntimeSnapshot(snapshot);

  int client = ConnectLoopback(port);
  EXPECT_TRUE(client >= 0);

  std::string line;
  EXPECT_TRUE(SendAll(client, "{\"op\":\"ping\",\"id\":7}\n"));
  EXPECT_TRUE(RecvLine(client, &line));
  EXPECT_TRUE(line == R"({"ok":true,"op":"ping","protocol_version":1,"id":7})");
  EXPECT_TRUE(active_events.load() == 1);

  EXPECT_TRUE(SendAll(client, "{\"op\":\"info\",\"id\":\"info-1\"}\n"));
  EXPECT_TRUE(RecvLine(client, &line));
  EXPECT_TRUE(line.find(R"("bundle_id":"com.miHoYo.GenshinImpact")") != std::string::npos);
  EXPECT_TRUE(line.find(R"("render_width":2560)") != std::string::npos);
  EXPECT_TRUE(line.find(R"("id":"info-1")") != std::string::npos);

  // Fire-and-forget ack:false should not produce a response before ping.
  EXPECT_TRUE(SendAll(client,
      "{\"op\":\"mouse_button\",\"button\":0,\"pressed\":true,\"x\":0.5,\"y\":0.5,\"ack\":false}\n"
      "{\"op\":\"key\",\"name\":\"W\",\"pressed\":true,\"ack\":false}\n"
      "{\"op\":\"ping\",\"id\":8}\n"));
  EXPECT_TRUE(RecvLine(client, &line));
  EXPECT_TRUE(line == R"({"ok":true,"op":"ping","protocol_version":1,"id":8})");

  auto cmds = WaitForCommands(&source, 2);
  EXPECT_TRUE(cmds.size() == 2);
  if (cmds.size() == 2) {
    EXPECT_TRUE(cmds[0].type == SocketCommandType::MouseButton);
    EXPECT_TRUE(cmds[0].has_position && cmds[0].button == 0 && cmds[0].pressed);
    EXPECT_TRUE(cmds[1].type == SocketCommandType::Key);
    EXPECT_TRUE(cmds[1].keycode == KeyCode::W && cmds[1].pressed);
  }

  // Oversized line returns an error JSON without desyncing subsequent commands.
  std::string too_long = std::string(kMaxSocketLineBytes + 64, 'x') + "\n";
  EXPECT_TRUE(SendAll(client, too_long));
  EXPECT_TRUE(RecvLine(client, &line));
  EXPECT_TRUE(line.find(R"("ok":false)") != std::string::npos);
  EXPECT_TRUE(SendAll(client, "{\"op\":\"ping\",\"id\":9}\n"));
  EXPECT_TRUE(RecvLine(client, &line));
  EXPECT_TRUE(line == R"({"ok":true,"op":"ping","protocol_version":1,"id":9})");

  // Abrupt disconnect must emit releases for held key W and held mouse button 0.
  close(client);
  auto releases = WaitForCommands(&source, 2);
  EXPECT_TRUE(releases.size() == 2);
  bool saw_key_release = false;
  bool saw_button_release = false;
  for (const auto& cmd : releases) {
    if (cmd.type == SocketCommandType::Key && cmd.keycode == KeyCode::W && !cmd.pressed) {
      saw_key_release = true;
    }
    if (cmd.type == SocketCommandType::MouseButton && cmd.button == 0 && !cmd.pressed) {
      saw_button_release = true;
    }
  }
  EXPECT_TRUE(saw_key_release);
  EXPECT_TRUE(saw_button_release);

  auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
  while (inactive_events.load() == 0 && std::chrono::steady_clock::now() < deadline) {
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  EXPECT_TRUE(inactive_events.load() == 1);

  // New client takeover releases held keys from previous client.
  int client_a = ConnectLoopback(port);
  EXPECT_TRUE(client_a >= 0);
  EXPECT_TRUE(SendAll(client_a, "{\"op\":\"key\",\"name\":\"Space\",\"pressed\":true}\n"));
  EXPECT_TRUE(RecvLine(client_a, &line));
  (void)WaitForCommands(&source, 1);

  int client_b = ConnectLoopback(port);
  EXPECT_TRUE(client_b >= 0);
  auto takeover_releases = WaitForCommands(&source, 1);
  EXPECT_TRUE(takeover_releases.size() == 1 &&
              takeover_releases[0].type == SocketCommandType::Key &&
              takeover_releases[0].keycode == KeyCode::Space &&
              !takeover_releases[0].pressed);

  // release_all releases held keys/buttons without disconnecting.
  EXPECT_TRUE(SendAll(client_b,
      "{\"op\":\"key\",\"name\":\"A\",\"pressed\":true,\"ack\":false}\n"
      "{\"op\":\"mouse_button\",\"button\":1,\"pressed\":true,\"ack\":false}\n"
      "{\"op\":\"release_all\",\"id\":10}\n"));
  EXPECT_TRUE(RecvLine(client_b, &line));
  EXPECT_TRUE(line == R"({"ok":true,"op":"release_all","id":10})");
  auto all_cmds = WaitForCommands(&source, 4);
  EXPECT_TRUE(all_cmds.size() == 4);
  bool saw_a_release = false;
  bool saw_b1_release = false;
  for (const auto& cmd : all_cmds) {
    if (cmd.type == SocketCommandType::Key && cmd.keycode == KeyCode::A && !cmd.pressed) {
      saw_a_release = true;
    }
    if (cmd.type == SocketCommandType::MouseButton && cmd.button == 1 && !cmd.pressed) {
      saw_b1_release = true;
    }
  }
  EXPECT_TRUE(saw_a_release);
  EXPECT_TRUE(saw_b1_release);

  close(client_a);
  close(client_b);

  source.Stop();
}

void TestSocketConfigDefaultsAndEnv() {
  const char* prev_raw = std::getenv("UNIDESK_SOCKET_ENABLE");
  const bool had_prev = (prev_raw != nullptr);
  const std::string prev_val = had_prev ? prev_raw : "";

  auto restore_env = [&]() {
    if (had_prev) {
      setenv("UNIDESK_SOCKET_ENABLE", prev_val.c_str(), 1);
    } else {
      unsetenv("UNIDESK_SOCKET_ENABLE");
    }
  };

  unsetenv("UNIDESK_SOCKET_ENABLE");
  EXPECT_FALSE(ResolveSocketInputConfig(false, 27182, "").enabled);
  EXPECT_TRUE(ResolveSocketInputConfig(true, 27182, "").enabled);

  setenv("UNIDESK_SOCKET_ENABLE", "1", 1);
  EXPECT_TRUE(ResolveSocketInputConfig(false, 27182, "").enabled);
  EXPECT_TRUE(ResolveSocketInputConfig(true, 27182, "").enabled);

  setenv("UNIDESK_SOCKET_ENABLE", "0", 1);
  EXPECT_FALSE(ResolveSocketInputConfig(true, 27182, "").enabled);
  EXPECT_FALSE(ResolveSocketInputConfig(false, 27182, "").enabled);

  restore_env();
}

}  // namespace

int main() {
  TestProtocolParsing();
  TestCoordinateConversion();
  TestSocketConfigDefaultsAndEnv();
  TestLoopbackTcpServer();
  if (g_failures > 0) {
    std::fprintf(stderr, "%d test assertions failed\n", g_failures);
    return 1;
  }
  std::printf("All socket protocol tests passed.\n");
  return 0;
}
