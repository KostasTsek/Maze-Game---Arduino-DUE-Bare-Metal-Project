# Maze Game - Arduino DUE Bare-Metal Project

A tilt-controlled maze game built from scratch (no Arduino libraries, no HAL)
for the Arduino DUE. The ball is steered by physically tilting the board —
an onboard gyroscope drives the movement, a 128×64 monochrome display renders
the maze and ball, and a buzzer/LED give feedback on collisions and winning.

This was the final project (Assignment 5) for a bare-metal embedded systems
course, built on top of the peripheral drivers written in earlier assignments.

## What it does

- On boot, a menu screen ("MAZE GAME / PRESS JOYSTICK") is shown.
- Pressing the joystick button starts the game: an 8×4 maze is drawn and a
  ball appears in the top-left cell.
- Tilting the board moves the ball. Tilt is read from the gyroscope's angular
  rate on the X/Y axes, filtered through a deadzone (to ignore drift/noise),
  scaled down by a sensitivity factor, and clamped to a max speed so the ball
  can never move fast enough to skip through a wall in a single frame.
- Colliding with a wall stops the ball at its previous position and plays a
  short "thud" tone.
- Reaching the center of the bottom-right cell triggers a win: a short jingle
  plays, the onboard LED blinks three times, and a "YOU WIN!" screen is shown.
- The joystick button can also be pressed mid-game to reset the maze.

## Hardware

- Arduino DUE (Atmel/Microchip SAM3X8E, ARM Cortex-M3)
- Mega sensor shield V2.4
- LCD12864 Shield V1.0
- Digital Piranha Green LED v2
- Gravity: Digital Speaker Module (FIT0449)
- Gravity: BMX160+BMP388 10 DOF Sensor

## Source layout

| File | Responsibility |
|---|---|
| `main.c` | Boot sequence: init timers, display, I2C, gyro, sound, ADC, then start the game and enter the main loop |
| `game.c` / `game.h` | Game state machine (`MENU` → `PLAYING` → `WIN`), tilt processing, win/collision feedback |
| `maze.c` / `maze.h` | Maze layout (per-cell wall bitmask), maze rendering, wall-collision check, win-zone check |
| `ball.c` / `ball.h` | Ball position, drawing/erasing on the frame buffer, movement with collision detection |
| `gyro.c` / `gyro.h` / `bmx160.h` | BMX160 driver: init, register read/write, angular rate reads |
| `display.c` / `display.h` / `font.c` / `font.h` | Frame-buffer graphics: pixels, characters, strings, numbers; pushes the buffer to the display over SPI |
| `spi.c` / `spi.h` | Low-level SPI peripheral driver (used by the display) |
| `i2c.c` / `i2c.h` | Low-level I2C peripheral driver, sync and async/DMA variants (used by the gyro) |
| `adc.c` / `adc.h` | ADC driver, used to read the joystick |
| `sound.c` / `sound.h` | Buzzer driver: generates a tone at a given frequency/duty cycle using a TC in PWM mode |
| `led.c` / `led.h` | Onboard LED on/off via direct PIO register writes |
| `tc.c` / `tc.h` | Timer Counter driver: delays (`tc_spinus`), PWM generation, used by sound and for game timing/debouncing |
| `nvic.c` / `nvic.h` | Interrupt controller helper functions |
| `aclock.c/.h`, `dclock.c/.h` | Clock configuration helpers left over from earlier assignments |

## Setup

### 1. Get the hardware

You'll need the hardware listed above.

### 2. Install the bare-metal toolchain

You'll need a system running Linux (Windows works too but may need some
tweaking).

1. Download the toolchain directory/repository. It bundles (for Linux
   and Windows) binaries for:
   - the arm-gcc compiler, assembler, and linker (10.3) for AArch32 with a
     bare-metal target (`arm-none-eabi`), from
     [developer.arm.com](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/downloads)
   - the `bossac` utility (1.7.0) used to flash the Arduino's ARM processor,
     from [github.com/shumatech/BOSSA](https://github.com/shumatech/BOSSA/releases)

   (Alternatively, download the toolchain source from the original pages and
   build it yourself for your OS.)
2. Extract/install the ARM tool binaries into a directory `$dira`, and point
   `ARMBIN` in the `Makefile` at `$dira/bin` (the directory containing the
   executables, e.g. `arm-none-eabi-gcc`).
3. Extract/install the `bossac` executable into a directory `$dirb`, and
   point `BOSSAC` in the `Makefile` at the executable itself, `$dirb/bossac`.
4. Set `SYSTEM_REPO` in the `Makefile` to the path of the `system` repo
   (providing the SAM3X8E startup code, linker script, and CMSIS headers).

## Building and flashing

Once the toolchain variables above are set:

```
make bin        # cross-compile and link build/main.bin
make download   # flash to the board over serial (set PROGRAMMING_PORT in the Makefile)
```

## Notes / known limitations

- The maze is a single fixed hardcoded layout (`maze_template` in `maze.c`),
  not procedurally generated.
- Gyro readings are used as a rate-of-tilt input rather than an absolute
  tilt angle, so the ball's speed depends on how fast the board is tilted
  rather than how far it's tilted from level.
- Collision detection checks the four pixels around the ball's next position
  against the frame buffer, which works well at this resolution/speed but
  assumes walls are drawn as solid single-pixel lines.

- Developers:
    - Konstantinos Tsekouras
    - Aikaterini Gyrakaki
- Available videos of the system are under ```\vids``` directory.
- This project was developed for the Computer Science Department class [HY428 Embedded Systems Lab](https://www.csd.uoc.gr/~hy428/assignments.html)