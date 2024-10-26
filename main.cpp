/**
 * @file main.cpp
 * @authors: Thad Selby, Luke ..., Joseph ..., Kaelin ...
 * @brief  BATTLESHIP!!!
 * @version 0.1
 * @date 2024-10-25
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#include <iostream>
#include "thadsFile.h"

using namespace std;


int main()
{
    char shipChoice, ship1=' ',ship2=' ', ship3=' ', ship4=' ',ship5=' ';int startShipCount=0,length=0;char board[NUM_COLUMNS][NUM_ROWS];
    superSimpleGameBoard(board);
    while (startShipCount<5){
        shipChoice =shipType(ship1,ship2, ship3, ship4,ship5,length);
        shipPlacement(shipChoice,length);
        startShipCount++;
    }


    return 0;
}
