# Exe research

Sonic the Hedgehog 4: Episode I, Steam, AppID 202530. As of 28 December 2026.
The work was done on a copy of the game outside the repo.

## Executables and protection

Neither exe is protected: they have no SteamStub section (`.bind`), the imports are readable
and the section entropy is normal. So nothing was bypassed.

| File | Size | SHA-256 |
|---|---:|---|
| `Sonic_vis.exe` | 2041856 B | `0F3E88A21F6AF4B977B1825E1DAD1B25086737A969DEF1EE03094A2A40C9AF2B` |
| `Sonic_xp.exe` | 2041344 B | `4E178743FC7F8AFB991E87F601AE840FB9DF5FC94CD827538657989CA6A5F2C6` |

Both are 32-bit with a preferred base address of `0x400000` and ASLR enabled. The addresses below are
relative to the preferred base, the mod adds the actual slide at runtime.

## Addresses

The addresses for `Sonic_vis.exe` are verified in the disassembly. Those for `Sonic_xp.exe` were found
by an exact code match with the addresses masked out.

| What | Sonic_vis | Sonic_xp |
|---|---|---|
| Parameter table, 7 rows of `0x68` | `580DB0` | `580DA0` |
| Movement dispatcher | `4EB7C0` | `4EB680` |
| Ground movement, call | `4E9370`, `4EB806` | `4E9230`, `4EB6C6` |
| Air movement, call | `4E8B80`, `4EB840` | `4E8A40`, `4EB700` |
| Rolling, call | `4E8420`, `4EB89E` | `4E82E0`, `4EB75E` |
| Input handling, jump to it | `4EBF80`, `4EC211` | `4EBE40`, `4EC0D1` |
| Homing check, call | `4E7250`, `4EC07E` | `4E7110`, `4EBF3E` |
| Fall start | `4EAD70` | `4EAC30` |
| References to the fall start in the state tables | `580278`, `5803A0` | `580268`, `580390` |
| Homing speed (double 61440.0) | `594918` | `594908` |
| Holding right, left | `4F18E0`, `4F1940` | `4F17B0`, `4F1810` |
| Animation change, attack enable | `4F2650`, `4F38B0` | `4F2520`, `4F3780` |
| Frame present, its only call | `452A60`, `4AEBBB` | `452A60`, `4AEAFB` |
| Pointer to `IDirect3DDevice9` | `5CFF3C` | `5CFF3C` |

Only in `Sonic_vis.exe` and only for orientation, the mod does not use them: object movement with slope
and gravity `4B4E80`, jump start `4ECA80`, homing start `4EC950`, air dash start
`4EC740`, homing flight `4EA880`, parameter setup `4F1BE0`, player pointer `64FB04`.

## Values

Fixed point, 4096 = 1 pixel per frame, 60 frames per second. Row 0, regular Sonic:

| Property | Value | In pixels |
|---|---:|---:|
| Ground acceleration | 145 | 0.035 |
| Top running speed | 36864 | 9.0 |
| Ground friction and braking | 1024 | 0.25 |
| Top rolling speed | 40960 | 10.0 |
| Rolling friction | 128 | 0.031 |
| Slope when running | 192 | 0.047 |
| Top speed from slopes | 53248 | 13.0 |
| Slope when rolling | 640 | 0.156 |
| Jump strength | 23130 | 5.647 |
| Gravity | 680 | 0.166 |
| Top falling speed | 61440 | 15.0 |
| Air acceleration | 256 | 0.0625 |
| Top air speed | 36864 | 9.0 |
| Air braking | 2048 | 0.5 |
| Homing speed | 61440 | 15.0 |

## Why the game moves differently from the Mega Drive

- **Air:** with no direction held it takes away 0.5 per frame, so Sonic stops from full speed
  in 18 frames. The Mega Drive takes away nothing.
- **Ground:** one value is used both for friction and for braking with the opposite direction.
- **Cap:** speed above the maximum is cut off.
- **Rolling:** with no direction held, friction doubles, and slopes act equally up and down.
- **Falling off an edge:** when Sonic rolls off, the ball turns into a normal fall.

## Reference

Names and logic were compared with the public decompilation of the Windows Phone 7 version
(`WanKerr/Sonic4Episode1`, commit `c28b534`). Rows 0 to 4 of the table have bit-identical
values in the PC version. Rows 5 and 6, the mine cart, differ. The repo contains no code from the decompilation.

## Confidence

| Finding | Confidence |
|---|---|
| The executables are not protected | certain |
| Addresses in `Sonic_vis.exe` | certain, disassembly and running the game |
| Addresses in `Sonic_xp.exe` | high, code match, the game started and the patch became active, not tried in a level |
| Values in the table | certain, read from both the exe and memory |
| Homing range of 192 px and field of view of about 80° | medium, from the WP7 version |

## Sonic4_ModLoader

Tried with v0.5.3 (bundled AliceModLoader as `d3d9.dll`): both DLLs loaded, and the
patch, overlay and gameplay worked. It was tried with its default settings and no other mods.

AliceModLoader does not load DLL mods for Episode 1, its code has `skipCodeModules = true` for it.
That is why the mod loads itself as `dinput8.dll`. The game uses a single function from that library.
