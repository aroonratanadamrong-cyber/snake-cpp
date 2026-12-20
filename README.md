# Snake

A classic snake game written in C++ using the Win32 API and legacy OpenGL (fixed-function `glBegin`/`glEnd`). No game engine or extra libraries: just Windows and OpenGL.

## How to play

Steer the snake to the blueberries. Each one adds a point and makes the snake one cell longer. If the snake hits a wall or its own body, it stops where it is, turns grey, and the game ends.

| Key | Action |
|---|---|
| Arrow keys | Change direction |
| R | Restart (after game over) |
| Esc | Quit |

## Features

- 21 × 21 checkerboard grid with the score shown above it
- Several blueberries on the board at once, and an eaten one reappears somewhere else
- Looping background music, plus sounds for eating and game over
- Bitmap images for the snake and food, with transparent backgrounds
- The head and tail turn to face the way they are moving
- Fixed-step movement (one cell every 150 ms) that doesn't depend on frame rate
- No 180° turns, including when two keys are pressed quickly within one step
- Food never spawns on the snake or on other food
- Game over on hitting a wall or the snake's own body, with instant restart

## Building

**Requirements**
- Windows
- Visual Studio 2026 with the **Desktop development with C++** workload (it includes the MSVC compiler, the Windows SDK and OpenGL32)

**Steps**
1. Open `Snake.slnx` in Visual Studio.
2. Set the toolbar to **Debug** and **x64**.
3. Press **F5** to build and run.

> Only the **Debug | x64** configuration is set up. It uses the Multi-Byte character set and the Windows subsystem (`WinMain` entry point). The other configurations will not build without changing those two settings.

> Using Visual Studio 2022? The project uses the v145 toolset. Right-click the project → **Retarget Projects** (or set Platform Toolset to v143 in project properties).

> Seeing a "Cannot open file" message, or hearing no sound? The game loads its `.bmp` images and `.wav` sounds from the folder it is run from. **F5** uses the project folder, so it works there. To run `Snake.exe` directly, copy the four `.bmp` files and three `.wav` files next to it first.

## Settings to play with

These constants are at the top of `Snake.cpp`:

| Constant | What it changes |
|---|---|
| `FOOD_QTY` | Number of blueberries on the board |
| `MOVE_INTERVAL_MS` | Time between steps, in milliseconds (lower is faster) |

## How it works

Everything is in `Snake.cpp`:

- **Game loop** (`WinMain`): handles input, moves the snake when it is time for the next step (`GetTickCount`), then draws every frame.
- **Snake**: two arrays (`snakeRow`, `snakeCol`), with index 0 as the head.
- **Moving**: each step works out the head's next cell and checks it for a crash (`isCrashed`) before anything moves. If it is safe, every piece copies the piece in front of it (tail to head), then the head moves. If there is food in that cell, the snake grows by one first.
- **Food**: two arrays (`foodRow`, `foodCol`), where the same index in both is one blueberry. `findFood` returns the index of the food in a cell, or -1 if there is none. `placeFood` moves one blueberry to a random free cell.
- **Drawing**: `drawCell` turns a grid cell into an OpenGL quad. `drawBoard`, `drawSnake` and `drawFood` build on it.
- **Images**: `initTexture` loads the 32-bit `.bmp` files once at startup. The head and tail images are drawn facing right. `getTurns` converts a direction into a number of quarter turns, and `drawCell` rotates the image by shifting its texture coordinates.
- **Score text**: `initFont` turns the letters of a Windows font into OpenGL display lists (`wglUseFontBitmaps`), and `drawText` draws a string with them.
- **Sound**: `PlaySound` plays the short effects. It can only play one sound at a time, so the music uses `mciSendString` instead.
- **Input** (`WindowProcedure`): arrow keys only change the direction. The timer does the moving.
