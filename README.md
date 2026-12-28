# Treasure Hunt

A maze game developed in C for the ATmega324PB microcontroller as a team project for CpE 3150 at Missouri S&T.

The player navigates a 16 × 16 maze, avoids walls, and reaches the treasure before time runs out. The game includes three difficulty levels (90, 60, and 30 seconds), a move counter, a Timer1 countdown, and LED and buzzer feedback.

## Versions

| Version | Controls | Serial terminal |
| --- | --- | --- |
| [Joystick](Treasure-Hunt/Treasure%20Hunt%20(Joystick)/) | Analog joystick and switches | 9600 baud, 8N1 |
| [WASD](Treasure-Hunt/Treasure%20Hunt%20(WASD)/) | Keyboard movement and menu keys | 38400 baud, 8N1 |

Open the corresponding `Treasure Hunt.atsln` in Atmel Studio or Microchip Studio to build for the ATmega324PB at 16 MHz. Use a serial terminal with ANSI escape sequence support.

The WASD version was tested successfully on hardware. The joystick version has an updated countdown display that still needs hardware verification.

## Team contributions

- **Linh:** Maze design, game logic, and integration.
- **Andrew:** Hardware.
- **Connor:** USART interface and timer.
