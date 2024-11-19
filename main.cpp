/**
 * @file main.cpp
 * @authors: Thad Selby, Luke Kellner, Joseph Moran, Kaelin Haler
 * @brief  BATTLESHIP!!!
 * @version 0.1
 * @date 2024-10-25
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <vector>
#include "battleship.h"
using namespace std;

int main()
{
    //write game stats to file
    ofstream outputFile;
    outputFile.open("battleship.log");
    if(!outputFile)
    {
        cout << "Error opening file for game stats!\n";
    }

    //define board arrays and local variables
    char enter='e';
    char placeType='R';
    char playerBoard[NUM_COLUMNS][NUM_ROWS];
    char computerBoard[NUM_COLUMNS][NUM_ROWS];

    //seed random number generator
    srand(time(NULL));

    //display welcome screen
    welcomeScreen();

    //press enter to continue
    while (enter !='\n')
    {
        cin.get(enter);
        system("clear");
    }

    //initialize all board arrays
    initializeBoard(playerBoard);
    initializeBoard(computerBoard);

    //display screen board arrays
    refreshBoards(playerBoard, computerBoard); 
    
    cout<<"Player #1 - place ships\n";
    //get manual or random choice
    while(true)
    {
        cout<< "Would you like to place manually or randomly? (M/R)\n"; //will call a random or manual function later
        cin>>placeType;
        placeType=toupper(placeType);  
        //validate user input
        if(placeType == 'R' || placeType == 'M')
        {
            break;
        }
        else
        {
            cout<<"Error, "<<placeType<<" is not an option.\n";
        }   
    }

    //place ships for player #1
    if (placeType=='M')
    {
        for(int j = 0; j < 5; j++)
        {
            //place each ship individually
            manualShipPlacement(playerBoard);
            //update board after each ship placement
            refreshBoards(playerBoard, computerBoard);
        }
    }
    else
    {
        //place all ships randomly
        randomShipPlacement(playerBoard);
        //update board after random placement
        refreshBoards(playerBoard, computerBoard);
    }
    
    //place ships for player #2
    randomShipPlacement(computerBoard);

    //update board after player 2 ship placement
    refreshBoards(playerBoard, computerBoard);
    cout << "Player #2 (the computer) has randomly placed its ships.\n";

    //pick starting player
    int startPlayer = 1+rand()%2;
    cout << "Player " <<startPlayer<< " starts first!\n";

    //define needed variables for game loop
    char rowChar;
    int colNum;
    int shipHit;
    bool shipSunk;
    bool playerWins;
    bool computerWins;

    //create a modifiable ship size array for each player
    int playerShipSize[NUM_SHIPS];
    int computerShipSize[NUM_SHIPS];

    //initialize each ship size array to match SHIP_SIZES
    for(int i = 0; i < NUM_SHIPS; i++)
    {
        playerShipSize[i] = SHIP_SIZES[i];
        computerShipSize[i] = SHIP_SIZES[i];
    }

    //execute computer's first turn if computer goes first
    if(startPlayer == 2)
    {
        //Player 2 (computer) generates a random shot
        while(true)
        {
            colNum = 1+rand()%10;
            rowChar = rand()%10 + 'A';
            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            if(availableShot == true)
            {
                break;
            }
        }

        //display shot
        cout << "Player " <<startPlayer<< "'s shot is (" <<rowChar<< " " <<colNum<< ")\n";

        //report result of shot
        shipHit = updateBoardIfHit(playerBoard, rowChar, colNum);
        if(shipHit == -1)
        {
            cout << "Player " <<startPlayer<< " missed!\n";
        }
        else
        {
            cout << "Player " <<startPlayer<< " just hit your " <<SHIP_NAMES[shipHit]<<"!\n";
        }

        //update ship size if ship was hit
        if(shipHit != -1)
        {
            shipSunk = updateShipSize(playerShipSize, shipHit);
        }

        //output move to battleship.log
        outputCurrentMove(outputFile, startPlayer, rowChar, colNum, shipHit, shipSunk);

        //update game board and clear game comments
        cout << "Press enter to update boards and continue to your turn: ";
        cin.ignore();
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);

    }

    //main game loop
    while(true)
    {
        //track current player
        int currentPlayer = 1;
        shipSunk = false;

        cout << "Player " <<currentPlayer<< "'s turn to shoot\n";

        //get shot from player
        cout << "Enter your shot as a row and column separated by a space (example \"b 4\"): ";
        cin >> rowChar >> colNum;
        rowChar = toupper(rowChar);

        //validate that shot is on the board and is available
        bool availableShot = checkShotIsAvailable(computerBoard, rowChar, colNum);
        while(availableShot == false)
        {
            cout << "Invalid shot - please try again.\n";
            cout << "Enter your shot (row number and column separated by a space): ";
            cin >> rowChar >> colNum;
            rowChar = toupper(rowChar);
            availableShot = checkShotIsAvailable(computerBoard, rowChar, colNum);
        }

        //report result of shot
        shipHit = updateBoardIfHit(computerBoard, rowChar, colNum);
        if(shipHit == -1)
        {
            cout << "Sorry, you missed. Better luck next time!\n";
        }
        else
        {
            cout << "Great shot! You hit the " <<SHIP_NAMES[shipHit]<<"!\n";
        }

        //update ship size if ship was hit
        if(shipHit != -1)
        {
            shipSunk = updateShipSize(computerShipSize, shipHit);
        }

        //check if ship was sunk
        if(shipSunk == true)
        {
            cout << "You sunk your opponent's " <<SHIP_NAMES[shipHit]<< "!\n";
        }

        //check for end of game
        playerWins = isWinner(computerBoard);
        if(playerWins == true)
        {
            cout << "Player " <<currentPlayer<< " has sunk all enemy ships!\n";
            cout << "You beat the computer!\n";
            break;
        }

        //output move to battleship.log
        outputCurrentMove(outputFile, currentPlayer, rowChar, colNum, shipHit, shipSunk);

        //update game board and clear game comments
        cout << "Press enter to update boards and continue to next player: ";
        cin.ignore();
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);

        //alternate to player 2
        currentPlayer++;
        shipSunk = false;

        //Player 2 (computer) generates a random shot
        while(true)
        {
            colNum = 1+rand()%10;
            rowChar = rand()%10 + 'A';
            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            if(availableShot == true)
            {
                break;
            }
        }

        //display shot
        cout << "Player " <<currentPlayer<< "'s shot is (" <<rowChar<< " " <<colNum<< ")\n";

        //report result of shot
        shipHit = updateBoardIfHit(playerBoard, rowChar, colNum);
        if(shipHit == -1)
        {
            cout << "Player " <<currentPlayer<< " missed!\n";
        }
        else
        {
            cout << "Player " <<currentPlayer<< " just hit your " <<SHIP_NAMES[shipHit]<<"!\n";
        }

        //update ship size if ship was hit
        if(shipHit != -1)
        {
            shipSunk = updateShipSize(playerShipSize, shipHit);
        }

        //check if ship was sunk
        if(shipSunk == true)
        {
            cout << "Player " <<currentPlayer<< " sunk your " <<SHIP_NAMES[shipHit]<< "!\n";
        }

        //check for end of game
        computerWins = isWinner(playerBoard);
        if(computerWins == true)
        {
            cout << "Player " <<currentPlayer<< " has sunk all enemy ships!\n";
            cout << "You lost to the computer!\n"; 
            break;
        }

        //output move to battleship.log
        outputCurrentMove(outputFile, currentPlayer, rowChar, colNum, shipHit, shipSunk);

        //update game board and clear game comments
        cout << "Press enter to update boards and continue to your turn: ";
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);

        ///////////////////////////////////////////////////////////////////////////////////////////////

    }
    cout<<endl;

    //display game stats
    outputStats(outputFile, playerBoard, computerBoard);
    outputFile.close();

    cout << "Great game! Come back to play Battleship again sometime!\n";

    return 0;
}
