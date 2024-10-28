/**
 * @file josephFile.cpp
 * @author Joseph Moran
 * @brief Function definition file
 * @date 2024-10-27
 */
#include "josephFile.h"

/**
 * @brief This function accepts the row and column entered by the user
 *        and checks to see if the shot is allowable.
 * @param board  board array
 * @param row    row coordinate entered by user
 * @param col    column coordinate entered by user
 * @return true  if shot is available
 * @return false if shot is outside the board or has already been made
 */
bool checkShotIsAvailable(char board[][NUM_COLUMNS], int row, int col)
{
    //check that row and column are in proper range
    if(row >= 1 && row <= 10 && col >= 1 && col <= 10)
    {
        //check that move is available
        if(board[row-1][col-1] == '*')
        {
            return true;
        }
    }
    return false;
}