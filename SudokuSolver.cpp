#include "SudokuSolver.hpp"
#include <iostream>
#include <vector>

using namespace std;

bool SudokuSolver::solve(SudokuBoard& board) {
    // Look for empty cell
    for (int row = 0; row < 9; row++)
        {
        for (int col = 0; col < 9; col++)
         {

            if (board.getCell(row, col) == 0)//Empty cell found at board[row][col]
             {
                // Try numbers 1-9
                for (int num = 1; num <= 9; num++)
                 {
                    // If number is valid here
                    if (board.isValidMove(row, col, num))
                     {
                        // Place the number
                        board.setCell(row, col, num);

                        // Try to solve the REST of the puzzle
                        if (solve(board))
                        {
                            return true; // Success!
                        }

                        // If we get here, our choice was wrong - remove it
                        board.setCell(row, col, 0);
                    }
                }

                // No number worked - puzzle can't be solved
                return false;
            }
        }
    }

    // No empty cells found - puzzle is solved!
    return true;
}
