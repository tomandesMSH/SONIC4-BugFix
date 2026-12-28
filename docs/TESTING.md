# Tests

Everything was done on 28 December 2026 on a copy of the game in a 1280x720 window.

## Verified in the game

| Test | Mod off | Mod on |
|---|---|---|
| Speed 5 in a jump, direction released | 0 after about 0.2 s | no loss |
| Speed 5 on the ground, direction released | 0 after about 0.35 s | still 3.4 after 0.56 s |
| Distance after release in the air | 22 px | 250 px |
| Rolling downhill in Splash Hill 1 | 2.7 to 3.7 | 3.0 to 8.9 and through the loop |
| Falling out of a roll | normal fall | stays in a ball |

- Homing: normal flies at 15 px per frame, weak at 9, off never locks on to a target.
- The chain of five enemies in Splash Hill 3 can be passed with the mod just as without it.
- F9 reloads the config and each switch takes effect on its own. F8 toggles the overlay.
- `Enabled=0` restores the original deceleration on the ground and in the air.
- Unknown exe: the mod writes nothing to the game and gives the reason in the log.
- Runs alongside AliceModLoader from Sonic4_ModLoader v0.5.3.

## Not verified

- **Fullscreen:** it stayed white on the test computer even without the mod, so the overlay could not be judged.
- `Sonic_xp.exe` in a level, only startup and the title screen.
- Super Sonic, bosses and playing whole levels to the end.
