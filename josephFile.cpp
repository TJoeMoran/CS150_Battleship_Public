/**
 * @file josephFile.cpp
 * @author Joseph Moran
 * @brief Function definition file
 * @date 2024-10-27
 */
#include "battleship.h"

/**
 * @brief redisplays the boards after an update
 * 
 * @param playerArray    player's board
 * @param computerArray  computer's board
 */
void refreshBoards(char playerArray[][NUM_COLUMNS], char computerArray[][NUM_COLUMNS])
{
    displayPlayerBoard(playerArray);
    displayComputerBoard(computerArray);
}

/**
 * @brief determines the color in which each board element is displayed
 * 
 * @param d  type of element to be displayed
 */
void chooseDisplayColor(char d)
{
    //select color for display
    if(d == '-')
    {
        cout << "\033[38;5;"<<27<<"m";  //display dashes as blue
    }
    else if(d == 'M')
    {
        cout << "\033[38;5;"<<227<<"m"; //display misses as yellow
    }
    else if(d == 'X')
    {
        cout << "\033[38;5;"<<9<<"m";   //display hits as red
    }
    else
    {
        cout << "\033[38;5;"<<247<<"m"; //display ships as gray
    }
}

/**
 * @brief This function accepts the row and column entered by the user
 *        and checks to see if the shot is allowable.
 * @param board  board array
 * @param row    row coordinate entered by user
 * @param col    column coordinate entered by user
 * @return true  if shot is available
 * @return false if shot is outside the board or has already been made
 */
bool checkShotIsAvailable(char boardArray[][NUM_COLUMNS], char row, int col)
{
    int rowIndex = row - 'A';
    //check that row and column are in proper range
    if(rowIndex >= 0 && rowIndex <= 9 && col >= 1 && col <= 10)
    {
        //check that move is available
        if(boardArray[rowIndex][col-1] != 'X' && boardArray[rowIndex][col-1] != 'M')
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief This function updates the board with a hit or miss symbol for each shot.
 *        If a ship is hit, the function returns the index of the ship.
 * 
 * @param boardArray  player or computer board
 * @param row  row coordinate
 * @param col  column coordinate
 * @return int   ship index (-1 if false)
 */
int updateBoardIfHit(char boardArray[][NUM_COLUMNS], char row, int col)
{
    int rowIndex = row - 'A';
    //check for hit
    for(int i = 0; i < NUM_SHIPS; i++)
    {
        if(boardArray[rowIndex][col-1] == SHIP_SYMBOLS[i])
        {
            boardArray[rowIndex][col-1] = 'X';

            return i;
        }
    }
    boardArray[rowIndex][col-1] = 'M';
    return -1;
}

/**
 * @brief This function decrements the size of a ship if it is hit and returns true if it is sunk.
 * 
 * @param shipSizeArray  size of each ship
 * @param num  index of ship
 * @return true   if ship is sunk
 * @return false   if ship has not yet sunk
 */
bool updateShipSize(int shipSizeArray[], int num)
{
    shipSizeArray[num]--;
    if(shipSizeArray[num] == 0)
    {
        return true;
    }
    return false;
}