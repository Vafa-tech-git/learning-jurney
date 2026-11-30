# 15 Puzzle

A console-based 4x4 sliding puzzle written in C++. The board contains tiles 1-15 and one empty space. Arrange the tiles in numerical order, with the empty space in the bottom-right corner, to win.

## Requirements

- A C++17-compatible compiler, such as `g++`

`Question.cpp` uses the header-only `Random.h` file in this directory to shuffle the board.

## Build and run

From this directory, compile the program:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic Question.cpp -o Question
```

Then start it:

```sh
./Question
```

The board starts in a shuffled, solvable arrangement.

## Controls

| Key | Action |
| --- | --- |
| `w` | Move a tile up |
| `a` | Move a tile left |
| `s` | Move a tile down |
| `d` | Move a tile right |
| `q` | Quit |

A move is possible only if the tile that would move is directly beside the empty space. Invalid moves leave the board unchanged.
