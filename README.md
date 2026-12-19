# Snake

A classic snake game written in C++ using the Win32 API and legacy OpenGL (fixed-function `glBegin`/`glEnd`). No game engine or extra libraries: just Windows and OpenGL.

## How to play

Steer the snake to the blueberry. Each one makes the snake one cell longer. If the snake hits a wall or its own body, it stops where it is, turns grey, and the game ends.

| Key | Action |
|---|---|
| Arrow keys | Change direction |
| R | Restart (after game over) |
| Esc | Quit |

## Features

- 21 × 21 checkerboard grid
- Bitmap images for the snake and food, with transparent backgrounds
- The head and tail turn to face the way they are moving
- Fixed-step movement (one cell every 150 ms) that doesn't depend on frame rate
- No 180° turns, including when two keys are pressed quickly within one step
- Food never spawns on the snake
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

> Seeing a "Cannot open file" message? The game loads its `.bmp` images from the folder it is run from. **F5** uses the project folder, so it works there. To run `Snake.exe` directly, copy the four `.bmp` files next to it first.

## How it works

Everything is in `Snake.cpp`:

- **Game loop** (`WinMain`): handles input, moves the snake when 150 ms have passed (`GetTickCount`), then draws every frame.
- **Snake**: two arrays (`snakeRow`, `snakeCol`), with index 0 as the head.
- **Moving**: each step works out the head's next cell and checks it for a crash (`isCrashed`) before anything moves. If it is safe, every piece copies the piece in front of it (tail to head), then the head moves. If there is food in that cell, the snake grows by one first.
- **Drawing**: `drawCell` turns a grid cell into an OpenGL quad. `drawBoard`, `drawSnake` and `drawFood` build on it.
- **Images**: `initTexture` loads the 32-bit `.bmp` files once at startup. The head and tail images are drawn facing right. `getTurns` converts a direction into a number of quarter turns, and `drawCell` rotates the image by shifting its texture coordinates.
- **Input** (`WindowProcedure`): arrow keys only change the direction. The timer does the moving.
