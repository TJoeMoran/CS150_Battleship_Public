/**
 * @file main.cpp
 * @authors: Thad Selby, Luke Kellner, Joseph Moran, Kaelin Haler
 * @brief  BATTLESHIP!!!
 * @version 0.1
 * @date 2024-10-25
 */

#include <iostream>
#include "battleship.h"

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

    //start of main game loop
    //Anything beyond the initial setup and display can go in this loop.
    while(true)
    {
        int rowNum, colNum;
        cout << "Player " <<currentPlayer<< "'s turn\n";
        if(currentPlayer == 1)
        {
            //get shot from player
            cout << "Enter your shot (row number and column number separated by a space): ";
            cin >> rowNum >> colNum;

            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(board, rowNum, colNum);
            if(availableShot == false)
            {
                cout << "Invalid shot - please try again.\n";
                cout << "Enter your shot (row number and column number separated by a space): ";
                cin >> rowNum >> colNum;
                availableShot = checkShotIsAvailable(board, rowNum, colNum);
            }
        }
        else
        {
            //Player 2 (computer) generates a random shot by calling function
            //need to write function to generate random shot
        }

        int shipNum = updateBoard(board, rowNum, colNum);
        if(shipNum == -1)
        {
            cout << "You missed\n";
        }
        else if(shipNum == 4)
        {
            cout << "You hit the destroyer!\n";
        }
    }





    return 0;
}
