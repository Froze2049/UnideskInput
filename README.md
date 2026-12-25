# UnideskInput

A mod plugin that activates the built-in PC mode in Unity mobile games and
provides full keyboard and mouse support, designed primarily for iOS games
running through PlayCover on macOS.

> Parts of the code are iOS-compatible, but this repository does not provide full
> support for iOS users.

> Using any mod plugin carries a risk of an account ban. Use at your own risk.

## Usage

1. Use PlayCover 4.0 or the Nightly build.
2. Download the dylib from the releases.
3. Right-click the game in PlayCover, open the "Misc" settings, find
   "Custom Plugin", and click "Add…" to select the downloaded dylib.
4. Open the "Keymapping" settings and disable keymapping to avoid conflicts.

Press `Command` + `,` to open the plugin settings.

## Local Socket Input Source

This feature is maintained on the dedicated `maaplaygi` branch (CI artifact
`UnideskInput-maaplaygi-dylib`), isolated from the clean `main` branch.

UnideskInput optionally listens for newline-delimited JSON (NDJSON, protocol v1)
input commands on loopback TCP (`127.0.0.1:27182` by default) and/or an
`AF_UNIX` socket. `socket_input_enabled` defaults to enabled only for Genshin
Impact and disabled for other games (such as Arknights: Endfield); it can still
be overridden via `UNIDESK_SOCKET_ENABLE=1/0` or `UserSettings.plist`.

Socket-injected events bypass window focus gating and keep held keys cleanly
released on disconnect, takeover, or `release_all`. When a client is connected
on macOS, the plugin also holds a `NSProcessInfo` activity assertion to mitigate
App Nap throttling.

Environment variable overrides (higher priority than `UserSettings.plist`):

| Variable | Description |
|---|---|
| `UNIDESK_SOCKET_ENABLE` | `0` to disable, `1` to enable the socket input source |
| `UNIDESK_SOCKET_PORT` | Loopback TCP port (`0`–`65535`; `0` disables TCP) |
| `UNIDESK_SOCKET_PATH` | Optional `AF_UNIX` socket path (empty disables UNIX socket) |

Supported operations (`"op"`): `ping`, `info`, `key`, `mouse_move_abs`,
`mouse_button`, `mouse_move_delta`, `mouse_scroll`, and `release_all`.
Include `"ack": false` on input commands (non-`ping`/`info`) to skip response
writes.

## Supported games

| Game | Instructions |
|---|---|
| Arknights | — |
| Arknights: Endfield | [View](GAME_NOTES.md#arknights-endfield) |
| Azur Promilia | — |
| Genshin Impact | — |
| Honkai: Star Rail | — |
| Lumin: Echo of Spacetime | [View](GAME_NOTES.md#lumin-echo-of-spacetime) |
| NIKKE | [View](GAME_NOTES.md#nikke) |
| Zenless Zone Zero | [View](GAME_NOTES.md#zenless-zone-zero) |

Extra steps and known issues for each game are documented in
[GAME_NOTES.md](GAME_NOTES.md).

## Building

```bash
./build.sh
```

## About libil2cpp.a

The library involves game reverse engineering, so it stays closed source to
avoid abuse.

## License

[MIT](LICENSE)
