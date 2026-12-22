# Chip 8 Emulator with debugger
My first emulator project.
It passes most common test roms like CORAX and FLAGS. Quirks can be toggled through command-line switches (see below).
## Screenshots
![](https://raw.githubusercontent.com/Stelios333/chip-8-cpp/master/screenshots/flags.png)
![](https://raw.githubusercontent.com/Stelios333/chip-8-cpp/master/screenshots/invaders.jpg)
![](https://raw.githubusercontent.com/Stelios333/chip-8-cpp/master/screenshots/test_suite.jpg)
## Command-line flags
Normal usage: ./Chip8_Emulator <path_to_rom>\
-sq \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Enable shift instruction quirk\
-iq \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Enabel I register quirk in FX55 & FX65\
-sw \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Sprites wrap instead of clipping\
-a \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Disable audio\
-t \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Trace mode\
-d \
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Debug mode
## Key mappings
F5 - Load save state\
F6 - Write save state
| Chip 8 Key | Keyboard Key |
| :--------: | :----------: |
| `1`        | `1`          |
| `2`        | `2`          |
| `3`        | `3`          |
| `4`        | `Q`          |
| `5`        | `W`          |
| `6`        | `E`          |
| `7`        | `A`          |
| `8`        | `S`          |
| `9`        | `D`          |
| `0`        | `X`          |
| `A`        | `Z`          |
| `B`        | `C`          |
| `C`        | `4`          |
| `D`        | `R`          |
| `E`        | `F`          |
| `F`        | `V`          |

# License
GPLv3 except font (Noto Sans Mono) which is MIT