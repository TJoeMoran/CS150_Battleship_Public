/**
 * @file josephFile.cpp
 * @author Joseph Moran
 * @brief Function definition file
 * @date 2024-10-27
 */
#include "battleship.h"

/**
 * @brief This function accepts the row and column entered by the user
 *        and checks to see if the shot is allowable.
 * @param board  board array
 * @param row    row coordinate entered by user
 * @param col    column coordinate entered by user
 * @return true  if shot is available
 * @return false if shot is outside the board or has already been made
 */
bool checkShotIsAvailable(char board[][NUM_COLUMNS], char row, int col)
{
    int rowIndex = row - 'a';
    //check that row and column are in proper range
    if(rowIndex >= 0 && rowIndex <= 9 && col >= 1 && col <= 10)
    {
        //check that move is available
        if(board[rowIndex][col-1] == '*')
        {
            return true;
        }
    }
    return false;
}

int updateBoard(char boardArray[][NUM_COLUMNS], char symbolArray[], char row, int col)
{
    int rowIndex = row - 'a';
    if(boardArray[rowIndex][col-1] == '*')
    {
        boardArray[rowIndex][col-1] == 'M';
        return -1;
    }
    else if(boardArray[rowIndex][col-1] == 'C')
    {
        boardArray[rowIndex][col-1] == 'X';
        return 0;
    }
    else if(boardArray[rowIndex][col-1] == 'B')
    {
        boardArray[rowIndex][col-1] == 'X';
        return 1;
    }
    else if(boardArray[rowIndex][col-1] == 'R')
    {
        boardArray[rowIndex][col-1] == 'X';
        return 2;
    }
    else if(boardArray[rowIndex][col-1] == 'S')
    {
        boardArray[rowIndex][col-1] == 'X';
        return 3;
    }
    else
    {
        boardArray[rowIndex][col-1] == 'X';
        return 4;
    }
}