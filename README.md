# Treasure Hunt

An embedded maze game written in C for the ATmega324PB microcontroller. Developed as a three-person team project for CpE 3150 (Microcontrollers) at Missouri University of Science and Technology, Fall 2026.

The goal is to navigate a fixed 16 × 16 maze and reach the treasure before the countdown expires.

## Features

- Joystick-controlled movement with wall and boundary detection.
- Three difficulty levels with a hardware-based countdown timer.
- Move counter and session-best results for each difficulty.
- USART terminal interface for menus, instructions, and gameplay.
- LED and buzzer feedback for movement, winning, and losing.
- Replay with the same maze.

## Gameplay

```text
################
#P###.##...#...#
#...#.#..###.#.#
###...#.##...#.#
#.#.#.#.#..###.#
#.#.#.....##...#
#...##.##....#.#
##.....#.###.#.#
##.###.#.....###
##...#.##.##.#.#
#..#.#....#....#
#.##.###.##.##.#
#.#....#....#..#
#.###.##.####.##
#..#..#..#....T#
################
```

`P` = Player · `T` = Treasure · `#` = Wall · `.` = Open path

| Difficulty | Time limit |
| --- | ---: |
| Easy | 90 seconds |
| Medium | 60 seconds |
| Hard | 30 seconds |

Use the joystick to move up, down, left, or right. Only valid moves increase the move counter. Reach the treasure before the timer reaches zero to win.

## Hardware and tools

- ATmega324PB microcontroller at 16 MHz
- Analog joystick and four switches
- LEDs and buzzer
- USART1 serial terminal (9600 baud, 8N1)
- C, AVR-GCC, and Atmel Studio / Microchip Studio

## Source structure

| Module | Responsibility |
| --- | --- |
| `main.c` | Game flow, menus, and module integration |
| `game.c` / `game.h` | Player movement, collision detection, and game states |
| `maze.c` / `maze.h` | 16 × 16 maze stored as a 32-byte bitmap |
| `hardware.c` / `hardware.h` | Joystick, switches, LEDs, and buzzer |
| `display.c` / `display.h` | USART terminal interface |
| `timer.c` / `timer.h` | Timer1 countdown and overflow interrupt |

## Build and run

1. Create an AVR-GCC C project in Atmel Studio or Microchip Studio for the ATmega324PB.
2. Add all six C source files and five header files from the [Treasure Hunt](Treasure%20Hunt/) folder.
3. Build the project and program the microcontroller with the generated HEX file.
4. Connect the serial terminal to USART1 and configure it for 9600 baud, 8 data bits, no parity, and 1 stop bit.
5. Use switches 1–4 to select menu options and the joystick to play.

**Development status:** This repository currently contains the joystick source from the original team project. A later locally compiled joystick revision and a WASD-controlled variant have been developed; their source updates are pending upload. The published snapshot predates the final USART compatibility fix.

## Team contributions

| Contributor | Responsibilities |
| --- | --- |
| Linh | Maze design, game logic, player movement, and final integration |
| Andrew | Hardware and physical inputs/outputs |
| Connor | USART interface and countdown timer |

