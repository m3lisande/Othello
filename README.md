# Othello move advisor

This project takes a board state for the game **Othello** (Reversi) and returns the **best next move** for the current player. It is written in C.

## What it does

- **Input**: An array of 64 integers representing the 8×8 Othello board, plus which player is to move (1 or 2).
- **Output**: The index of the recommended square to play (0–63), using a heuristic that prefers corners, then edges, then any legal move.

## Board representation

The board is a **64-element array** in **row-major order** (row 0 first, then row 1, etc.):

- Index `i` corresponds to row `i/8` and column `i%8`.
- **Values**:
  - `0` — empty square
  - `1` — player 1 (black)
  - `2` — player 2 (white)

Example: index 0 = top-left, index 7 = top-right, index 56 = bottom-left, index 63 = bottom-right.

## Strategy

The code:

1. Computes all **legal moves** for the current player (flips along rows, columns, and diagonals).
2. Scores them with an **heuristic**:
   - **Corners** (0, 7, 56, 63) — highest priority
   - **Edge squares** — next
   - **Other legal moves** — lowest priority
3. Returns the **index** of the chosen move (first best according to that order).

The main entry point is **`strategie(grille, joueur)`** in `othello.c`: it takes the board array and the player (1 or 2) and returns the recommended cell index.

## How to build

You need a C compiler (e.g. GCC). From the project directory:

```bash
make
```

This builds the `othello` executable from `othello.c` and `dicts.c`.

To run the built program:

```bash
./othello
```

Note: the default `main` in `othello.c` is empty, so `./othello` does nothing yet. To get a move recommendation you would either:

- Use the project as a **library**: link against `othello.c` and `dicts.c` and call `strategie(grille, joueur)` with your board and player, or  
- Add a small driver in `main` that fills a `grille[64]`, sets `joueur`, calls `strategie(grille, joueur)`, and prints the returned index.

There is also a separate test program **`othtest.c`**, which can be compiled and run on its own (e.g. `gcc -o othtest othtest.c` and `./othtest`) to try board/display logic; it does not call `strategie` by default.

## Files

| File           | Role |
|----------------|------|
| `othello.c`    | Core game logic: legal moves, heuristic, `strategie(grille, joueur)` |
| `othello_mela.c` / `othello_mela.h` | Variant `strategie_mela` using dictionaries (e.g. for transposition tables) |
| `dicts.c` / `dicts.h` | Hash table (dictionary) implementation used by the mela variant |
| `othtest.c`    | Standalone test program (e.g. printing a grid) |
| `Makefile`     | Builds `othello` from `othello.c` and `dicts.c` |

## Example (conceptual)

```c
int grille[64] = { /* 0=empty, 1=black, 2=white */ };
int joueur = 1;  // black to move
int coup = strategie(grille, joueur);  // best move index 0–63
// Use coup (e.g. row = coup/8, col = coup%8) to place the piece.
```
