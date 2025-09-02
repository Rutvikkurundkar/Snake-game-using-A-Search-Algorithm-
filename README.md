# Snake Game with A* Pathfinding 🐍⭐

This is a Snake Game implemented in **C++**, where the snake uses the **A* search algorithm** to automatically find the path to the fruit.

## Features
- A* pathfinding with Manhattan distance heuristic
- Snake avoids its own tail
- Hybrid control: player can use `WASD` keys or let A* control the snake
- Score tracking
- Works on Windows console

## Controls
- `W` → Up
- `A` → Left
- `S` → Down
- `D` → Right
- `X` → Exit

## How to Run
```bash
g++ snake_astar.cpp -o snake
./snake
