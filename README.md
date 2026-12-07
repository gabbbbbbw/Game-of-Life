# Conway's Game of Life

An interactive cellular-automaton simulation built in C++ using SFML.

The program uses a 40 × 40 grid where each cell is either alive or dead. Each generation, every cell checks its eight surrounding neighbours and follows Conway's Game of Life rules.

## Features

- Interactive 40 × 40 cell grid
- Left-click to create live cells
- Right-click to erase cells
- Single-generation stepping
- Pause and resume simulation
- Adjustable simulation speed
- Random grid generation
- Clear grid control
- Delta-time-based generation timing

## Controls

| Key / Input | Action |
|---|---|
| Left mouse button | Create a live cell |
| Right mouse button | Erase a cell |
| `S` | Advance one generation while paused |
| `Space` | Pause or resume simulation |
| `Up` / `Down` | Increase or decrease simulation speed |
| `R` | Generate a random pattern |
| `C` | Clear the grid |

## Implementation

Each cell is stored as either `1` for alive or `0` for dead in a one-dimensional vector. The program converts each row and column coordinate into a vector index.

For every generation, the program counts the eight neighbouring cells around each position. It stores the calculated results in a separate `nextCells` grid before swapping it with the current grid. This prevents updated cells from affecting other calculations during the same generation.

## Conway's Rules

- A live cell with fewer than two neighbours dies.
- A live cell with two or three neighbours survives.
- A live cell with more than three neighbours dies.
- A dead cell with exactly three neighbours becomes alive.

## How to Run

1. Clone or download this repository.
2. Open the Visual Studio solution file.
3. Ensure SFML 3 is configured for the project.
4. Build and run the program.

## Demo

[Watch the demonstration video](https://youtu.be/fqZTgHSXWRc)
