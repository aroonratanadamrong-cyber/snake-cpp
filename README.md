# Snake

A classic snake game written in C++ using the Win32 API and legacy OpenGL (fixed-function `glBegin`/`glEnd`). No game engine or extra libraries: just Windows and OpenGL.

## How to play

Steer the snake to the blue food. Each piece of food makes the snake one cell longer. The snake wraps around the edges of the board. If it runs into its own body, the game ends and the snake turns grey.

| Key | Action |
|---|---|
| Arrow keys | Change direction |
| R | Restart (after game over) |
| Esc | Quit |

## Features

- 21 × 21 checkerboard grid
- Fixed-step movement (one cell every 150 ms) that doesn't depend on frame rate
- No 180° turns, including when two keys are pressed quickly within one step
- Food never spawns on the snake
- Game over on self-collision, with instant restart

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

## How it works

Everything is in `Snake.cpp`:

- **Game loop** (`WinMain`): handles input, moves the snake when 150 ms have passed (`GetTickCount`), then draws every frame.
- **Snake**: two arrays (`snakeRow`, `snakeCol`), with index 0 as the head. Each step, every piece copies the piece in front of it (tail to head), then the head moves.
- **Drawing**: `drawCell` turns a grid cell into an OpenGL quad. `drawBoard`, `drawSnake` and `drawFood` build on it.
- **Input** (`WindowProcedure`): arrow keys only change the direction. The timer does the moving.
