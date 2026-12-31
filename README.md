# Super Tic-Tac-Toe

A 3x3 tic-tac-toe game where each cell is itself another tic-tac-toe board. For two players, played in the terminal.

## Compiling and running

g++ -std=c++20 -O2 Jogo.cc -o jogo.exe
./jogo.exe

## Rules

- X goes first and can play anywhere.
- The cell chosen on a small board determines which board the opponent must play on next.
- If that board is already won or full, the opponent may choose any other board.
- The winner is the first to win three boards in a row, column, or diagonal.

## How to play

Enter the row and column (from 0 to 2), separated by a space. For example: `0 2` represents the top-right corner.

When you are free to choose a board, the game will first ask for the large board (the overall grid) and then for the position within that board.
