# Gauss Elimination Game

A console-based C++ matrix puzzle. The game creates a random square matrix and challenges you to transform it into the identity matrix using row and column operations before you run out of moves. You can also check the determinant or claim that the matrix is not invertible.

## How to play

1. Enter your name and the order of the square matrix. The order must be at least 2.
2. The game fills the matrix with random integers from 0 to 9 and displays it.
3. Choose an operation from the menu. Row and column numbers start at 1.
4. Win by turning the matrix into the identity matrix within the move limit (`n² + 2`, where `n` is the matrix order). If the determinant is zero, you can choose **Not Invertible Matrix** to win.

### Available operations

| Menu choice | Operation | What to enter |
| --- | --- | --- |
| 1 | Swap rows | Two row numbers |
| 2 | Scale a row | Row number and scalar |
| 3 | Add a scaled row to another row | Target row, source row, scalar |
| 4 | Swap columns | Two column numbers |
| 5 | Scale a column | Column number and scalar |
| 6 | Add a scaled column to another column | Target column, source column, scalar |
| 7 | Show determinant | Nothing else |
| 8 | Claim the matrix is not invertible | Nothing else |
| 9 | Quit | Confirm whether to quit |

Enter scalars as a decimal (for example, `0.5`) or a fraction (for example, `1/2`). Use one format at a time.

## Build and run

You need a C++ compiler such as `g++`. Keep `GaussEliminationGame.cpp` and `GaussEliminationGame.hpp` in the same folder. From that folder, run:

```sh
g++ -std=c++11 GaussEliminationGame.cpp -o GaussEliminationGame
```

Then start the game:

- Windows PowerShell: `./GaussEliminationGame.exe` (if your compiler produced an `.exe`; otherwise use `./GaussEliminationGame`)
- macOS or Linux: `./GaussEliminationGame`

## Files

- `GaussEliminationGame.cpp` contains the scalar input parser and the program's main game loop.
- `GaussEliminationGame.hpp` defines the `MatrixGame` class, matrix operations, determinant calculation, win checks, and leaderboard functions.

## Leaderboard

The game appends results to `Leader Board.txt` in the program's current working directory. Choose **Show LeaderBoard** at the end of a game to display that file. The list is not sorted.
