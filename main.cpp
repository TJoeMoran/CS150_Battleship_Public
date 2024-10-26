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
    // Thads stuff, not fully working, so if you want to, you can comment this section out &&&&&&&&&&&&&&&&&&&&&&&&&&
    char shipChoice, ship1=' ',ship2=' ', ship3=' ', ship4=' ',ship5=' ';int startShipCount=0,length=0;char board[NUM_COLUMNS][NUM_ROWS]; int startPlayer,currentPlayer;
    srand(time(NULL)); startPlayer = 1+rand()%2; currentPlayer=startPlayer;    
    superSimpleGameBoard(board);
    for (int i=0;i<3;i++){ // start up, allows players to place all ships
        cout<<"Player #"<<currentPlayer<<endl;
        for (int j=0; startShipCount<5;j++){
            shipChoice =shipType(ship1,ship2, ship3, ship4,ship5,length,currentPlayer);
            shipPlacement(shipChoice,length,currentPlayer,board);
        }
        updateGameBoard(board);
        if (currentPlayer==1){ //will alternate the players.
            currentPlayer=2;
        }else if (currentPlayer==2){
            currentPlayer=1;
        }        
    }//                                                                                  &&&&&&&&&&&&&&&&&&&&&&&&&&&







    return 0;
}
