# Can the levels be completed

## Conclusion

- **With the air dash (`AirDash=1`), no place was found that cannot be passed without homing.**
- **With both `Mode=off` and `AirDash=0`, three places could not be passed**, see the table.
  Two of them are over a bottomless pit.
- With the new physics and normal homing, the robot passed every gap where this combination was
  tried. A direct comparison with the original physics was made at the end of Splash Hill 3, with the same result.

Nobody played the levels from start to finish. Places were picked from the level data, and the
suspicious ones were tried in the game by a robot.

## Method

1. `tools/levels.py` read all 17 maps and listed the enemies that hang over a deep
   drop. This gave 61 groups.
2. Places with solid ground or another route were ruled out using the map.
3. Sonic was moved to the remaining places in the game and the robot tried them with and without homing.
   The level was reloaded before each attempt so that no enemies were missing.

## Tried in the game

| Level | Place (x) | No homing, with air dash | No homing, no air dash | Weak homing |
|---|---|---|---|---|
| Splash Hill 3 | 2578 to 3000 | passed | **failed** | not tried |
| Splash Hill 3 | 14800 to 15000 | fell to the lower route | fell to the lower route | not tried |
| Splash Hill 3 | 15772 to 16320, bottomless | passed, 1 of 6 timings | **failed** | passed |
| Casino Street 2 | 5450 to 5700 | passed | failed, there is a lower route below | passed |
| Casino Street 2 | 9990 to 10560 | passed | failed, there is a lower route below | passed |
| Casino Street 2 | 13570 to 13700 | not tried | passed | not tried |
| Mad Gear 1 | 20001 to 20416, bottomless | reached the pillar and went on | not tried | passed on the second attempt |
| Mad Gear 1 | 20448 to 20790, bottomless | passed, 1 of 17 attempts with a dash | **failed** | failed, see below |
| Mad Gear 2 | 17400 to 17680 | not needed | passed at the cost of a hit | not tried |

### Hardest places

**Mad Gear 1, second steam jet (x 20448).** An enemy stands at the edge of the roof and knocks Sonic
into the pit. The air dash has to be pressed late in the fall, at a speed of roughly
5 px per frame. With weak homing the robot failed because it dashed too early. A late dash
works the same in all modes, so it should help there too, but that has not been tried.

**Splash Hill 3, ending (x 15772).** A row of enemies lies exactly on the flight path from the spring.
Without homing you need to dash while still rising.

## From the data only

- **Splash Hill 1 and 2, Casino Street 1 and 3, Lost Labyrinth 1 to 3:** there is ground, a platform,
  a rope or a spring below the suspicious places. They were not tried in the game.
- **Remaining places in Splash Hill 3, Casino Street 2, Mad Gear 1 and 2:** according to the map they have
  ground, a rope, a spring, a jet or a platform. They were not tried in the game.
- **Mad Gear 3, all bosses and E.G.G. Station:** no group of enemies over a pit.
  Boss fights without homing were not tried.
- **Special stages and the mine cart:** the mod does not change their physics.
