/**
 * @file main.cpp
 * @authors: Thad Selby, Luke Kellner, Joseph Moran, Kaelin Haler
 * @brief  BATTLESHIP!!!
 * @version 0.1
 * @date 2024-10-25
 */

#include <iostream>
#include "battleship.h"
#include "luke.h"
#include "kaelinFile.h"

using namespace std;


int main()
{
    //Luke stuff so far
    char enter='e';
    char board[NUM_COLS][NUM_ROWS];
    welcomeScreen();
    while (enter !='\n')
    {
    cin.get(enter);
    }
    initializeBoard(board);
    displayBoard(board);
    // Thads stuff, not fully working, so if you want to, you can comment this section out &&&&&&&&&&&&&&&&&&&&&&&&&&

    char shipChoice, ship1=' ',ship2=' ', ship3=' ', ship4=' ',ship5=' ';
    int startShipCount=0,length=0,startPlayer,currentPlayer;
    char board[NUM_COLUMNS][NUM_ROWS]; 
    srand(time(NULL)); startPlayer = 1+rand()%2; currentPlayer=startPlayer;    
    superSimpleGameBoard(board);
    for (int i=0;i<3;i++){ // start up, allows players to place all ships
    }
    //variables and arrays for main
    // char shipChoice,
    //      ship1=' ',
    //      ship2=' ', 
    //      ship3=' ', 
    //      ship4=' ',
    //      ship5=' ';
    // int startShipCount = 0,
    //     length = 0,
    //     startPlayer,
    //     currentPlayer;
    // char board[NUM_COLUMNS][NUM_ROWS]; 
    
    // srand(time(NULL)); //choose randomly who starts first
    // startPlayer = 1+rand()%2; 
    // currentPlayer=startPlayer;   

    // superSimpleGameBoard(board); //display starting board

    // for (int i=0;i<3;i++) //start up, allows players to place all ships
    // {
    //     cout<<"Player #"<<currentPlayer<<endl;
    //     for (int j=0; startShipCount<5;j++)
    //     {
    //         shipChoice =shipType(ship1, ship2, ship3, ship4, ship5, length, currentPlayer);
    //         shipPlacement(shipChoice, length, currentPlayer, board);
    //     }
    //     updateGameBoard(board);
    //     if(currentPlayer==1)     //will alternate the players
    //     {
    //         currentPlayer=2;
    //     }
    //     else if(currentPlayer==2)
    //     {
    //         currentPlayer=1;
    //     }        
    // }//                                                                                  &&&&&&&&&&&&&&&&&&&&&&&&&&&



    //Joseph's stuff
    //start of main game loop
    //Anything beyond the initial setup and display can go in this loop.
    //Comment out any of this code if you need to - some of it doesn't work
    char shipChoice,
         ship1=' ',
         ship2=' ', 
         ship3=' ', 
         ship4=' ',
         ship5=' ';
    int startShipCount = 0,
        length = 0,
        startPlayer,
        currentPlayer;
    char board[NUM_COLUMNS][NUM_ROWS]; 

    // srand(time(NULL)); //choose randomly who starts first
    // startPlayer = 1+rand()%2; 
    // currentPlayer=startPlayer;   
    currentPlayer = 1;

    //superSimpleGameBoard(board); //display starting board
    initializeBoard(board);
    displayBoard1(board);

    for (int i = 0; i < 2; i++) //start up, allows players to place all ships
    {
        cout<<"Player #"<<currentPlayer<<endl;
        // for (int j = 0; startShipCount < 5; j++)
        // {
        //     shipChoice = shipType(ship1, ship2, ship3, ship4, ship5, length, currentPlayer);
        //     shipPlacement(shipChoice, length, currentPlayer, board);
        // }
        placeShips(board);
        updateGameBoard(board);
        if(currentPlayer==1)     //will alternate the players
        {
            currentPlayer=2;
        }
        else if(currentPlayer==2)
        {
            currentPlayer=1;
        }        
    }

    while(true)
    {
        char rowChar;
        int colNum;
        cout << "Player " <<currentPlayer<< "'s turn\n";
        if(currentPlayer == 1)
        {
            //get shot from player
            cout << "Enter your shot (row number and column number separated by a space): ";
            cin >> rowChar >> colNum;

            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(board, rowChar, colNum);
            if(availableShot == false)
            {
                cout << "Invalid shot - please try again.\n";
                cout << "Enter your shot (row number and column number separated by a space): ";
                cin >> rowChar >> colNum;
                availableShot = checkShotIsAvailable(board, rowChar, colNum);
            }
        }
        else
        {
            //Player 2 (computer) generates a random shot by calling function
            //need to write function to generate random shot
            cout << "Computer takes random shot\n";
        }

    //     int shipNum = updateBoard(board, rowChar, colNum);
    //     if(shipNum == -1)
    //     {
    //         cout << "You missed\n";
    //     }
    //     else if(shipNum == 0)
    //     {
    //         cout << "You hit the destroyer!\n";
    //     }
    //     else if(shipNum == 1)
    //     {
    //         cout << "You hit the destroyer!\n";
    //     }
    //     else if(shipNum == 2)
    //     {
    //         cout << "You hit the destroyer!\n";
    //     }
    //     else if(shipNum == 3)
    //     {
    //         cout << "You hit the destroyer!\n";
    //     }
    //     else
    //     {
    //         cout << "You hit the destroyer!\n";
    //     }
    }





    return 0;
}
