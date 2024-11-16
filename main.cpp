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
    ofstream outputFile;
    outputFile.open("battleship.log");
    outputCurrentMove(&outputFile);
    outputStats(&outputFile); 

    //Luke stuff so far
    char enter='e';
    char playerBoard[NUM_COLUMNS][NUM_ROWS];
    char computerBoard[NUM_COLUMNS][NUM_ROWS];
    welcomeScreen();
    while (enter !='\n')
    {
        cin.get(enter);
        system("clear");
    }

    //initialize all board arrays
    initializeBoard(playerBoard);
    initializeBoard(computerBoard);

    //display screen board arrays
    displayPlayerBoard(playerBoard);
    displayComputerBoard(computerBoard);

    // Thads stuff, not fully working, so if you want to, you can comment this section out &&&&&&&&&&&&&&&&&&&&&&&&&&

    int startPlayer,currentPlayer;
    char placeType='R';
    int playersPlaced=0; 
    srand(time(NULL)); 
    startPlayer = 1+rand()%2; 
    //currentPlayer=startPlayer; 

    cout<<"Player #1 - place ships\n";
    //get manual or random choice
    while(true)
    {
        cout<< "Would you like to place manually or randomly? (M/R)\n"; //will call a random or manual function later
        cin>>placeType;
        placeType=toupper(placeType);  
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
            manualShipPlacement(playerBoard);
            //update boards after each ship placement
            displayPlayerBoard(playerBoard);
            displayComputerBoard(computerBoard);
        }
    }
    else
    {
        for(int j = 0; j < 5; j++)
        {
            randomShipPlacement(playerBoard);
        }
    }
    //update board after random placement
    displayPlayerBoard(playerBoard);
    
    //place ships for player #2
    for(int j = 0; j < 5; j++)
    {
        randomShipPlacement(computerBoard);
    }
    //update board after player 2 ship placement
    displayComputerBoard(computerBoard);

    //alternate players
    // if(currentPlayer==1)
    // {
    //     currentPlayer=2;
    // }
    // else if(currentPlayer==2)
    // {
    //     currentPlayer=1;
    // }      
    //playersPlaced++;          
        
    // displayPlayerBoard(playerBoard); //can change to the computer board later, this is just to show us the random placements so we know it is working                                                                    
    // displayComputerBoard(computerBoard);        
                                             //&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&


    //Joseph's stuff
    //start of main game loop

    //Anything beyond the initial setup and display can go in this loop.
    //Comment out any of this code if you need to - some of it doesn't work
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
    //currentPlayer = 1;

    //superSimpleGameBoard(board); //display starting board
    // initializeBoard(board);
    // displayBoard1(board);


    while(true)
    {
        // initializeBoard(board);
        // placeShips(board);
        // displayBoard1(board);    
        //int currentPlayer = 1;
        char rowChar;
        int colNum;
        cout << "Player " <<currentPlayer<< "'s turn\n";
        if(currentPlayer == 1)
        {
            //get shot from player
            cout << "Enter your shot (row number and column separated by a space): ";
            cin >> rowChar >> colNum;
            rowChar = toupper(rowChar);

            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            while(availableShot == false)
            {
                cout << "Invalid shot - please try again.\n";
                cout << "Enter your shot (row number and column separated by a space): ";
                cin >> rowChar >> colNum;
                rowChar = toupper(rowChar);
                availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            }
        }
        else
        {
            //Player 2 (computer) generates a random shot by calling function
            //need to write function to generate random shot
            colNum = 1+rand()%10;
            rowChar = rand()%10 + 'A';
            cout << "Computer takes random shot\n";
            //validate that shot is on the board and is available
            bool availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            while(availableShot == false)
            {
                cout << "Invalid shot - please try again.\n";
                cout << "Enter your shot (row number and column separated by a space): ";
                cin >> rowChar >> colNum;
                rowChar = toupper(rowChar);
                availableShot = checkShotIsAvailable(playerBoard, rowChar, colNum);
            } 
        }

        //update game board
        int shipHit = updateBoardIfHit(playerBoard, rowChar, colNum);

        //report result of shot
        if(shipHit == -1)
        {
            cout << "You missed.\n";
        }
        else
        {
            cout << "You hit the " <<SHIP_NAMES[shipHit]<<"!\n";
        }

        int shipStatus[] = {};
        for(int i = 0; i < NUM_SHIPS; i++)
        {
            shipStatus[i] = SHIP_SIZES[i];
        }

        //update ship size if ship was hit
        bool shipSunk;
        if(shipHit == -1)
        {
            break;
        }
        else
        {
            shipSunk = updateShipSize(shipStatus, shipHit);
        }

        //check if ship was sunk
        if(shipSunk == true)
        {
            cout << "You sunk the " <<SHIP_NAMES[shipHit]<< "!\n";
        }
    }
    
    return 0;
}
