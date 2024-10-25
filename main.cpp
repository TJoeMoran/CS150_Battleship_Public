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
    char shipChoice, ship1=' ',ship2=' ', ship3=' ', ship4=' ',ship5=' ';int startShipCount=0,length=0;
    while (startShipCount<5){
        shipChoice =shipType(ship1,ship2, ship3, ship4,ship5,length);
        cout<<shipChoice<<endl; //checking if function works well and double checking
        shipPlacement(shipChoice,length);
        startShipCount++;
    }


    return 0;
}
