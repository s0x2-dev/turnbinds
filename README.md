# TurnBinds Legacy

**English** · [Русский](README.ru.md)

[![Latest release](https://img.shields.io/github/v/release/s0x2-dev/turnbinds?label=release)](https://github.com/s0x2-dev/turnbinds/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/s0x2-dev/turnbinds/total)](https://github.com/s0x2-dev/turnbinds/releases)
![Windows x64](https://img.shields.io/badge/Windows-x64-0078D4)
[![License: MIT](https://img.shields.io/badge/license-MIT-green)](LICENSE.md)

Hold a key to turn left or right at a speed you choose in **CS:GO Legacy**. TurnBinds simulates horizontal mouse movement for surf and other movement modes. It does not change your in-game settings.

**[Download for Windows x64](https://github.com/s0x2-dev/turnbinds/releases/latest/download/turnbinds-windows-x64.zip)** · [Eco Mode](#performance) · [Build from source](#development)

## Usage

1. Extract the ZIP to a writable folder and run `turnbinds.exe`. To update, close TurnBinds, replace the executable and keep `turnbinds.ini` next to it.
2. Select `+left` or `+right`, press **Enter**, then press the key or mouse button you want. Existing game binds still work: binding A/D here will not disable strafing in the game.
3. Set `sensitivity` and `m_yaw` to match the game. Pick a `cl_yawspeed` and leave `enabled` on.
4. Return to the game. By default, turning works only while `csgo.exe` has focus and the cursor is hidden. For other Source games, close the app and set `legacy_only=0` under `[turnbinds]` in the INI.

| Keys | Action |
| --- | --- |
| ↑ / ↓ | Select a row |
| Enter | Rebind a key or edit a number; press Enter again to confirm a number |
| ← / → | Select a preset or switch a setting off / on |
| Esc or Ctrl+C | Quit and save settings |

### Performance

**`eco_mode` is on by default**, including when upgrading from an INI without that setting. It limits simulated movements to **250 Hz** or your configured `rate`, whichever is lower. It does not change your physical mouse's polling rate. Turn distance is calculated from elapsed time so the target speed stays the same.

If FPS drops while you move the mouse and hold a bind, compare the same turn in the same scene with `eco_mode` on and off. Select the row and press **←** to disable the cap or **→** to restore it. Fewer events can reduce processing work, but turns may feel less smooth. An FPS gain is not guaranteed.

For a separate check, close the app and run `.\turnbinds.exe --dry-run` from PowerShell in its folder. The `[dry run]` window still polls keys and calculates turns but sends no mouse movement. Restart normally to turn again.

### Variables

| Setting | What it controls |
| --- | --- |
| `cl_yawspeed` | Target turn speed in degrees per second. The initial presets are `75 120 210`. |
| `cl_anglespeedkey` | Multiplier while holding `+speed`. For example, `0.5` halves the speed. |
| `sensitivity`, `m_yaw` | Match these to the game so the calculated turn distance is correct. |
| `cycle` | Switch to the next preset in game. |

Enter numbers separated by spaces to create presets. Give each numeric row either one shared value or the same number of values as the other lists. For example, `cl_yawspeed` of `120 210 300` and `sensitivity` of `1.0 2.0 3.0` change together. If `cycle` is Mouse4 and the second preset is selected, keep sensitivity in sync in the game console:

```text
bind MOUSE4 "toggle sensitivity 1.0 2.0 3.0"
sensitivity 2.0
```

### Developer settings

Move down past the last row until the selector disappears, then press **Enter**.

- `rate` (default `1000`): maximum simulated updates per second before the Eco Mode cap.
- `sleep` (default `3500`): minimum wait in 100 ns units (`3500` = 0.35 ms). The loop requests a 4 ms wait when idle. During turns it uses the effective rate interval up to 4 ms. A longer `sleep` takes precedence.

## Anti-cheat software

TurnBinds uses simulated mouse input. Servers and anti-cheat software may restrict or block it. Check the rules before playing; compatibility is not guaranteed.

## Development

On Windows x64, use a C++23 MinGW-w64 toolchain, Ninja and CMake 3.28.3 or newer. From the repository root:

```sh
cmake -S . -B ../build-turnbinds -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build ../build-turnbinds
ctest --test-dir ../build-turnbinds --output-on-failure
```

Tests simulate timing without sending mouse input; they do not measure FPS. To cross-compile with Docker instead, run `docker build . -o ./build --progress=plain`.

[GitHub Actions](.github/workflows/release.yml) builds and tests pull requests and pushes to `master`. For a release, update the numeric and text versions in [turnbinds.rc](src/turnbinds.rc) and push a tag matching `ProductVersion` (`X.Y.Z-legacy.N`). Only tag pushes publish `turnbinds-windows-x64.zip` after the checks pass.

## Credits

Based on [turnbinds by mat (t5mat)](https://github.com/t5mat/turnbinds). [s0x2-dev](https://github.com/s0x2-dev) maintains the independent Legacy edition, including CS:GO focus detection, Eco Mode and input diagnostics. Distributed under the [MIT License](LICENSE.md).
