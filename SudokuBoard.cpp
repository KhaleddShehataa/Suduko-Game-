#include"SudokuBoard.hpp"


SudokuBoard::SudokuBoard()
{
    board=vector<vector<int>>(9, vector<int>(9, 0)); //Initializing the 9x9 board with all zeroes
}

SudokuBoard::SudokuBoard(const vector<vector<int>>& hard_coded)
{
    if(hard_coded.size()!=9)
    {
        throw invalid_argument("Board must have exactly 9 rows");
    }
    else
    {
        for(int i=0;i<9;i++)
        {
            if(hard_coded[i].size()!=9)
            {
                throw invalid_argument("Each row must have exactly 9 columns");
                break;
            }
        }
    }
    for(int r=0;r<9;r++)
    {
        for(int c=0;c<9;c++)
        {
            if(hard_coded[r][c]<0 || hard_coded[r][c]>9)
            {
                throw invalid_argument("Cell values must be between 0 and 9");
            }
        }
    }
    board=hard_coded;
}

void SudokuBoard::displayBoard() const
{
    for(int i=0;i<9;i++)
    {
        if(i%3==0)
            cout<<"-------------------------\n";
        for(int j=0;j<9;j++)
        {
            if(j%3==0)
                cout<<"| ";
            if(board[i][j]==0)
            {
                cout<<". ";
            }
            else
            {
                cout<<board[i][j]<<" ";
            }
        }
        cout<<"|\n";
    }
    cout<<"-------------------------\n\n";
}

int SudokuBoard::getCell(int row,int col) const
{
    if(row < 0 || row > 8 || col < 0 || col > 8)
    {
        throw out_of_range("Row and column must be between 0-8");
    }
    return board[row][col];
}

bool SudokuBoard::setCell(int row, int col, int value)
{
    if(row < 0 || row > 8 || col < 0 || col > 8 || value < 0 || value > 9)
    {
        return false;
    }
    board[row][col] = value;
    return true;
}

bool SudokuBoard::isValidMove(int row, int col, int value) const
{
    if (row < 0 || row > 8 || col < 0 || col > 8) return false;
    if (value < 1 || value > 9) return false;
    if (board[row][col] != 0) return false; //Can't overwrite already filled cell


    // Check row constraint
    for (int c = 0; c < 9; c++)
    {
        if (board[row][c] == value) return false;
    }
    // Check column constraint
    for (int r = 0; r < 9; r++)
    {
        if (board[r][col] == value) return false;
    }
    // Check 3x3 box constraint
    int boxRow = (row / 3) * 3; //Gets the row of top left cell of the 3x3 box
    int boxCol = (col / 3) * 3; //Gets the column of top left cell of the 3x3 box
    for (int r = boxRow; r < (boxRow + 3); r++)
    {
        for (int c = boxCol; c < (boxCol + 3); c++)
        {
            if (board[r][c] == value) return false;
        }
    }
    return true;
}

bool SudokuBoard::isBoardFull() const
{
    for(int i=0;i<9;i++)
    {
        for(int j=0;j<9;j++)
        {
            if (board[i][j] == 0) return false;
        }
    }
    return true;
}
