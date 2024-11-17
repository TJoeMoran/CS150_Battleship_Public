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
    refreshBoards(playerBoard, computerBoard);

    // Thads stuff, not fully working, so if you want to, you can comment this section out &&&&&&&&&&&&&&&&&&&&&&&&&&

    //int startPlayer, currentPlayer;
    char placeType='R';
    // int playersPlaced=0; 
    srand(time(NULL)); 
    //startPlayer = 1+rand()%2; 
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
            refreshBoards(playerBoard, computerBoard);
        }
    }
    else
    {
        randomShipPlacement(playerBoard);
        //update boards after random placement
        refreshBoards(playerBoard, computerBoard);
    }
    
    //place ships for player #2
    randomShipPlacement(computerBoard);
    //update board after player 2 ship placement
    refreshBoards(playerBoard, computerBoard);
    cout << "Player #2 (the computer) has randomly placed its ships.\n";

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

    int startPlayer = 1+rand()%2;
    cout << "Player " <<startPlayer<< " starts first!\n";

    char rowChar;
    int colNum;
    int shipHit;

    if(startPlayer == 2)
    {
        //Player 2 (computer) generates a random shot by calling function
        //need to write function to generate random shot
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

        // //update game board
        // system("clear");
        // refreshBoards(playerBoard, computerBoard);

        cout << "Press enter to update boards and continue to your turn: ";
        cin.ignore();
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);
    }

    //main game loop
    while(true)
    {
        int currentPlayer = 1;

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

        // //update game board
        // system("clear");
        // refreshBoards(playerBoard, computerBoard);

        cout << "Press enter to update boards and continue to next player: ";
        cin.ignore();
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);

        //alternate to player 2
        currentPlayer++;

        //Player 2 (computer) generates a random shot by calling function
        //need to write function to generate random shot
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

        // //update game board
        // system("clear");
        // refreshBoards(playerBoard, computerBoard);

        cout << "Press enter to update boards and continue to your turn: ";
        cin.ignore();
        cin.get();
        system("clear");
        refreshBoards(playerBoard, computerBoard);

        // int shipStatus[] = {};
        // for(int i = 0; i < NUM_SHIPS; i++)
        // {
        //     shipStatus[i] = SHIP_SIZES[i];
        // }

        //update ship size if ship was hit
        // bool shipSunk;
        // if(shipHit == -1)
        // {
        //     break;
        // }
        // else
        // {
        //     shipSunk = updateShipSize(shipStatus, shipHit);
        // }

        // //check if ship was sunk
        // if(shipSunk == true)
        // {
        //     cout << "You sunk the " <<SHIP_NAMES[shipHit]<< "!\n";
        // }

    }

    return 0;
}
