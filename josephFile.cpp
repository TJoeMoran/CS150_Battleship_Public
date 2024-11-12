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
bool checkShotIsAvailable(char boardArray[][NUM_COLUMNS], char row, int col)
{
    int rowIndex = row - 'A';
cout << "Row Index = " <<rowIndex<<endl;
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

int updateBoard(char boardArray[][NUM_COLUMNS], char row, int col)
{
    int rowIndex = row - 'A';
    //check for hit
    for(int i = 0; i < NUM_SHIPS; i++)
    {
        if(boardArray[rowIndex][col-1] == SHIP_SYMBOLS[i])
        {
            boardArray[rowIndex][col-1] == 'X';
            return i;
        }
    }
    boardArray[rowIndex][col-1] == 'M';
    return -1;
    // if(boardArray[rowIndex][col-1] == 'C')
    // {
    //     boardArray[rowIndex][col-1] == 'X';
    //     return 0;
    // }
    // else if(boardArray[rowIndex][col-1] == 'B')
    // {
    //     boardArray[rowIndex][col-1] == 'X';
    //     return 1;
    // }
    // else if(boardArray[rowIndex][col-1] == 'R')
    // {
    //     boardArray[rowIndex][col-1] == 'X';
    //     return 2;
    // }
    // else if(boardArray[rowIndex][col-1] == 'S')
    // {
    //     boardArray[rowIndex][col-1] == 'X';
    //     return 3;
    // }
    // else
    // {
    //     boardArray[rowIndex][col-1] == 'X';
    //     return 4;
    // }
}

bool updateShipSize(int shipSizeArray[], int num)
{
    shipSizeArray[num]--;
    if(shipSizeArray[num] == 0)
    {
        return true;
    }
    return false;
}

// void placeShips(char boardArray[NUM_ROWS][NUM_COLUMNS])
// {
//     for(int i = 0; i < NUM_SHIPS; i++)
//     {
//         //choose random start position
//         int startRow = 1+rand()%10;
//         int startCol = 1+rand()%10;
//         //choose random direction
//         char direction = ' ';
//         int directionNum = 1+rand()%4;
//         if(directionNum == 1)
//         {
//             direction = 'u';
//         }
//         else if(directionNum == 2)
//         {
//             direction = 'd';
//         } 
//         else if(directionNum == 3)
//         {
//             direction = 'l';
//         }
//         else
//         {
//             direction = 'r';
//         }
//         //place each ship
//         if(direction == 'u')
//         {
//             for(int j = 0; j < SHIP_SIZES[i]; j++)
//             {
//                 if(boardArray[startRow-j][startCol] == '*')
//                 {
//                     boardArray[startRow-j][startCol] = SHIP_SYMBOLS[i];
//                 }
                
//             }

//         }
//         else if(direction == 'd')
//         {
//             for(int j = 0; j < SHIP_SIZES[i]; j++)
//             {
//                 boardArray[startRow+j][startCol] = SHIP_SYMBOLS[i];
//             }
//         }
//         else if(direction == 'l')
//         {
//             for(int j = 0; j < SHIP_SIZES[i]; j++)
//             {
//                 boardArray[startRow][startCol-j] = SHIP_SYMBOLS[i];
//             }
//         }
//         else
//         {
//             for(int j = 0; j < SHIP_SIZES[i]; j++)
//             {
//                 boardArray[startRow][startCol+j] = SHIP_SYMBOLS[i];
//             }
//         }

//     }
// }

// void initializeBoard(char boardArray[NUM_ROWS][NUM_COLUMNS])
// {
//     for (int i = 0; i < NUM_COLUMNS; i++)
//     {
//         for (int j = 0; j < NUM_ROWS; j++)
//         {
//             boardArray[i][j]='*';
//         }
//     }
// }

// void displayBoard1(char boardArray[NUM_ROWS][NUM_COLUMNS])
// {
//     cout <<setw(17)<< "Board #1\n";
//     cout <<"    A B C D E F G H I J\n";
//     for (int i = 0; i < NUM_COLUMNS; i++)
//     {
//         cout <<left<<setw(2)<< i+1 << "| ";
//         for (int j = 0; j < NUM_ROWS; j++)
//         {
//             cout <<boardArray[i][j]<< ' ';
//         }
//         cout << '|' <<endl;
//     }    
// }