# DnDTableOverhaulNanoTest

Manual Nano 33 IoT test copy for the old table sketch.

- Board: `arduino:samd:nano_33_iot`
- Data pin: `5`
- LEDs: `300`
- Serial baud: `9600`

## Compact Serial Commands

Wrap every command in `#`.

```text
#A:w#                         Ambient water mode
#A:F#                         Ambient fire mode
#C:1#                         Combat mode on
#C:0#                         Combat mode off
#N:4#                         Use the 4-player table layout
#HP:40/40,32/40,16/40,8/40#   Set current/max HP
#HP:48/40,40/40,16/40,8/40#   Show overheal as blue overlay
#HP:100,80,40,20#             Set HP percentages, legacy shorthand
#DS:1/0,0/2,3/0,0/3#          Set death-save successes/failures
#DSCLEAR#                      Clear all death-save displays
#DEMO#                         Run the presentation recording demo
#DSTEST#                       Run the built-in death-save animation demo
#IDX:0-60,62-122,173-235,237-299#  Set bar ranges
#OH#                           Show obvious 150% overheal on all bars
#TEST#                         Run the short combat animation test
```

Combat mode activation flashes the whole strip red three times, then scrolls the current bar state on.
Combat mode deactivation scrolls the bars backward and resumes the previous ambient effect.
HP updates animate synchronously across all players. Prefer `current/max` values; the sketch derives the visible percentage internally.
Current HP above max HP is shown as a blue overheal bar starting from the same side as the base bar.
Death saves replace the player's health bar while that player is at 0 HP. The first three sections are green successes and the last three are red failures. Three successes shows the stable blink; three failures runs the dead scroll-off.

## Legacy Payload

The old full payload shape is still accepted:

```text
#S*Ct*Ew*N4*P48/40,32/40,16/40,8/40,*D00,00,00,00,*I0,60,62,122,173,235,237,299,*T0,*#
```
