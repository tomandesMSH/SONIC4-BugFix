# Sonic 4 Physics Fix

A mod for **Sonic the Hedgehog 4: Episode I** (Steam, PC) that brings the movement closer to
the Mega Drive games. It only changes the memory of the running game, never its files.

## What it changes

- **Inertia:** Sonic no longer stops right away when you release the direction, especially in the air.
- **Rolling:** gains speed downhill.
- **Running downhill:** slopes speed you up more than in the original game.
- **Rolling off ramps:** Sonic stays in a ball when he rolls off an edge.
- **Homing attack:** normal, weaker, or off. The air dash can be turned off separately.

Each change has its own switch in the config.

## Installation

1. Download the zip from [Releases](https://github.com/tomandesMSH/SONIC4-BugFix/releases).
2. Copy `dinput8.dll` and `S4PhysicsFix.ini` into the game folder, next to `Sonic_vis.exe`.
3. Start the game.

To uninstall, delete both files, and `S4PhysicsFix.log` if it is there.

## Controls

| Key | Function |
|---|---|
| F8 | overlay with speed and state |
| F9 | reloads `S4PhysicsFix.ini` |

The keys and all values can be changed in `S4PhysicsFix.ini`, which describes each of them.

## Supported versions

The mod knows both Steam executables, `Sonic_vis.exe` and `Sonic_xp.exe`. It identifies the version
by SHA-256 and also checks the memory contents before writing. **On an unknown version it changes
nothing** and says so in `S4PhysicsFix.log`.

Works together with [Sonic4_ModLoader](https://github.com/OSA413/Sonic4_ModLoader) v0.5.3.

## Known limitations

- With both `Mode=off` and `AirDash=0`, some places could not be passed, see
  [docs/LEVELS.md](docs/LEVELS.md).
- The mod does not change special stages or the mine cart ride.
- The overlay in fullscreen, Super Sonic and boss fights are untested.
- `Sonic_xp.exe` has only been tested up to the title screen.

## Building

You need Visual Studio with the C++ tools for x86. Run `build.cmd`, the result is in `build\`.

## Documentation

- [docs/RESEARCH.md](docs/RESEARCH.md): addresses, values and confidence
- [docs/LEVELS.md](docs/LEVELS.md): whether the levels can be completed
- [docs/TESTING.md](docs/TESTING.md): what has and has not been verified

This repo contains no game files. The mod was made with the help of AI.
