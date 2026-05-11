#include "SudokuGame.hpp"


void SudokuGame::run(vector<vector<int>>& initBoard)
{
    intro();
    SudokuBoard gameBoard(initBoard);
    vector<int> rowIndexOfPrevMoves;
    vector<int> colIndexOfPrevMoves;
    int gameEnded=0;
    while(1)
    {
        if(gameEnded) break;
        if(victoryCheck(gameBoard)) break;

        cout<<"\n\n      Current Board:      \n";
        gameBoard.displayBoard();
        displayChoices();

        char validChoice;
        do
        {
            validChoice=1;
            string c;
            int choice=0;
            getline(cin,c);
            if(c.empty())
            {
                validChoice=0;
            }
            else
            {
                for(int i=0,l=c.length();i<l;i++)
                {
                    if(!isdigit(c[i]))
                    {
                        validChoice=0;
                        break;
                    }
                }
            }
            if(validChoice)
            {
                choice=stoi(c);
            }
            switch(choice)
            {
            case 1:
                {
                    enterMove(gameBoard,rowIndexOfPrevMoves,colIndexOfPrevMoves);
                    break;
                }
            case 2:
                {
                    solveAutomatically(gameEnded,gameBoard);
                    break;
                }
            case 3:
                {
                    undo(gameBoard,rowIndexOfPrevMoves,colIndexOfPrevMoves);
                    break;
                }
            case 4:
                {
                    resetBoard(gameBoard,rowIndexOfPrevMoves,colIndexOfPrevMoves);
                    break;
                }
            case 5:
                {
                    exit(gameEnded);
                    break;
                }
            default:
                {
                    validChoice=0;
                    cout<<"Invalid Choice, Enter a value from 1 to 5\n\n";
                    cout<<"Choice: ";
                    break;
                }
            }

        }while(!validChoice);

    }
}

void SudokuGame::intro()
{
    cout<<"Welcome to Sudoku Game [Developed by: Khaled Mohamed Hussein]\n";
}

bool SudokuGame::victoryCheck(SudokuBoard& b)
{
    if(b.isBoardFull())
    {
        cout<<"        VICTORY!!        \n\n";
        cout<<"The Final Puzzle is:\n";
        b.displayBoard();
        cout<<"\n\n          Game ended";
        return true;
    }
    else
    {
        return false;
    }
}

void SudokuGame::displayChoices()
{
    cout<<"1)Enter a move\n";
    cout<<"2)Solve automatically\n";
    cout<<"3)Undo\n";
    cout<<"4)Reset board\n";
    cout<<"5)Exit game\n\n";
    cout<<"Choice: ";
}

void SudokuGame::enterMove(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateColumn)
{
    int row,column,value;

    cout<<"Enter row(1-9): ";
    char validRow;
    do
    {
        validRow=1;
        string r;
        getline(cin,r);
        if(r.empty())
        {
            validRow=0;
        }
        else
        {
            for(int i=0,l=r.length();i<l;i++)
            {
                if(!isdigit(r[i]))
                {
                    validRow=0;
                    break;
                }
            }
        }
        if(validRow)
        {
            row=stoi(r);
            if(row<1 || row>9)
            {
                validRow=0;
            }
        }
        if(!validRow)
        {
            cout<<"Invalid, row must be between 1 and 9: ";
        }
    }while(!validRow);


    cout<<"\nEnter column(1-9): ";
    char validCol;
    do
    {
        validCol=1;
        string c;
        getline(cin,c);
        if(c.empty())
        {
            validCol=0;
        }
        else
        {
            for(int i=0,l=c.length();i<l;i++)
            {
                if(!isdigit(c[i]))
                {
                    validCol=0;
                    break;
                }
            }
        }
        if(validCol)
        {
            column=stoi(c);
            if(column<1 || column>9)
            {
                validCol=0;
            }
        }
        if(!validCol)
        {
            cout<<"Invalid, column must be between 1 and 9: ";
        }
    }while(!validCol);


    cout<<"\nEnter value(1-9): ";
    char validValue;
    do
    {
        validValue=1;
        string v;
        getline(cin,v);
        if(v.empty())
        {
            validValue=0;
        }
        else
        {
            for(int i=0,l=v.length();i<l;i++)
            {
                if(!isdigit(v[i]))
                {
                    validValue=0;
                    break;
                }
            }
        }
        if(validValue)
        {
            value=stoi(v);
            if(value<1 || value>9)
            {
                validValue=0;
            }
        }
        if(!validValue)
        {
            cout<<"Invalid, value must be between 1 and 9: ";
        }
    }while(!validValue);


    //Now we have correct row and column and value
    row--;
    column--;
    if(currentBoard.isValidMove(row,column,value))
    {
        currentBoard.setCell(row,column,value);
        cout<<"Move Accepted!!\n";
        updateRow.push_back(row);
        updateColumn.push_back(column);
    }
    else
    {
        cout<<"Move can't be done :(\n";
    }
}

void SudokuGame::solveAutomatically(int& e,SudokuBoard& currentBoard)
{
    SudokuSolver solve;
    if(solve.solve(currentBoard))
    {
        cout<<"\n\n     Puzzle Solved!!\n";
        currentBoard.displayBoard();
        exit(e);
        return;
    }
    else
    {
        cout<<"\nPuzzle can't be solved :(\n";
        return;
    }
}

void SudokuGame::undo(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateCol)
{
    if(updateRow.size()==0)
    {
        cout<<"\nCan't undo initial sudoku puzzle!\n";
        return;
    }
    currentBoard.setCell(updateRow[updateRow.size()-1],updateCol[updateCol.size()-1],0);
    updateRow.pop_back();
    updateCol.pop_back();
    return;
}

void SudokuGame::resetBoard(SudokuBoard& currentBoard,vector<int>& updateRow,vector<int>& updateCol)
{
    if(updateRow.size()==0)
    {
        cout<<"\nThis is the initial board!\n";
    }
    while(updateRow.size())
    {
        undo(currentBoard,updateRow,updateCol);
    }
}

void SudokuGame::exit(int& e)
{
    cout<<"\n\n(Program ends)\n\n";
    e=1;
}
