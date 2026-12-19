# Tic-Tac-Toe

A C++ console game with two modes: two human players, or a human playing against a computer that uses minimax with alpha-beta pruning.

## Build and run

Requires a C++11-compatible compiler.

```sh
g++ -std=c++11 -Wall -Wextra -pedantic Project_TicTacToe.cpp -o tic-tac-toe
./tic-tac-toe
```

On Windows, build with `g++ -std=c++11 -Wall -Wextra -pedantic Project_TicTacToe.cpp -o tic-tac-toe.exe` and run `tic-tac-toe.exe`.

Choose single-player or two-player mode, then enter a board position from 1 to 9 as shown on screen.
