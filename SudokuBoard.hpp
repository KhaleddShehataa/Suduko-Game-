#ifndef SUDOKUBOARD_HPP_INCLUDED
#define SUDOKUBOARD_HPP_INCLUDED

#include<iostream>
#include<vector>

using namespace std;

class SudokuBoard{
private:
    vector<vector<int>> board;   //Creating 2D vector representing the sudoku board

public:
    SudokuBoard();
    SudokuBoard(const vector<vector<int>>& hard_coded);

    void displayBoard() const;

    int getCell(int row,int col) const;
    bool setCell(int row, int col, int value);

    bool isValidMove(int row, int col, int value) const;

    bool isBoardFull() const;


};

#endif // SUDOKUBOARD_HPP_INCLUDED
