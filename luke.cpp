/**
 * @file battleship.cpp
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2024-10-25
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "battleship.h"
#include "luke.h"
/**
 * @brief Prints rules of the game and message that tells players
 *  to press enter to continue - Luke
 * 
 */
void welcomeScreen()
{
    cout<<"----- Welcome to Battleship! -----"<<endl<<endl;
    cout<<"Rules: "<<endl<<"1. This is a two player game, you are Player1 "
    <<endl<<"2. When the game starts, you will either manually or randomly place your ships."
    <<endl<<"3. When it is your turn, put in coordinates you would wish to attack, first row, then column."
    <<endl<<"4. If your guess hits, you will be given another guess."
    <<endl<<"5. If you miss, the next player gets to guess."
    <<endl<<"6. First player to sink all of the others ships wins."
    <<endl<<endl<<"Press enter to start the game."<<endl<<endl;
}
/**
 * @brief Initializes the game board to all -
 * 
 */
void initializeBoard(char board[][NUM_COLS])
{
    for (int i = 0; i<NUM_ROWS; i++)
    {
        for (int j = 0; j<NUM_COLS; j++)
        {
            board[i][j]='-';
        }
    }
}
/**
 * @brief displays the board just for my stuff
 * 
 * @param board 
 */
void displayBoard(const char board[][NUM_COLS])
{
    cout<<"  0 1 2 3 4 5 6 7 8 9"<<endl;
    for (int i = 0; i<NUM_ROWS; i++)
    {
        cout<<i<<" ";
        for (int j = 0; j<NUM_COLS; j++)
        {
            cout<<board[i][j]<<" ";
        }
        cout<<endl;
    }
}
//What goes in main to work this
// char enter='e';
//     char board[NUM_COLS][NUM_ROWS];
//     welcomeScreen();
//     while (enter !='\n')
//     {
//     cin.get(enter);
//     }
//     initializeBoard(board);
//     displayBoard(board);

    
//     return 0;