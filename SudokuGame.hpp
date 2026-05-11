#ifndef SUDOKUGAME_HPP_INCLUDED
#define SUDOKUGAME_HPP_INCLUDED

#include <iostream>
#include<string>
#include<cctype>
#include <vector>
#include "SudokuBoard.hpp"
#include "SudokuSolver.hpp"

using namespace std;

class SudokuGame{
public:
    void run(vector<vector<int>>& initBoard);


private:
    void intro();
    bool victoryCheck(SudokuBoard& b);
    void displayChoices();

    void enterMove(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateColumn);
    void solveAutomatically(int& e,SudokuBoard& currentBoard);
    void undo(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateCol);
    void resetBoard(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateCol);
    void exit(int& e);

};



#endif // SUDOKUGAME_HPP_INCLUDED
