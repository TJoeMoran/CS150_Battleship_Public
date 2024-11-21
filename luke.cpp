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
#include <unistd.h>
#include <iostream>
#include "battleship.h"
void SetCursor(int x, int y);
void clear(){cout<<"\033[2J";}
// int main()
// {
//     char board[NUM_COLUMNS][NUM_ROWS];
//     welcomeScreen();
//     cin.get();
//     initializeBoard(board);
//     displayPlayerBoard(board);


//     return 0;
// }

/**
 * @brief Shows beginning animation and prints rules of the game and message that tells players
 *  to press enter to continue - Luke
 * 
 */
void welcomeScreen()
{
    system("clear");
    cout<<"\033[?"<<25<<"l";
    for (int i=1; i<54; i++)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(i, 8);
        cout<<"          ==| "<<endl;
        SetCursor(i, 9);
        cout<<"           _|_            "<<endl;
        SetCursor(i, 10);
        cout<<"          |___|_          "<<endl;
        SetCursor(i, 11);
        cout<<"-\\_______//__ooo\\_________"<<endl;
        SetCursor(i, 12);
        cout<<" [|                      /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(50000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>76; j--)
    {
        clear();
        SetCursor(j-12, ((100-j)/2));
        cout<<"\033[38;5;"<<228<<"m";
        cout<<"/";
        cout<<"\033["<<0<<"m";
        SetCursor(54, 8);
        cout<<"          ==| "<<endl;
        SetCursor(54, 9);
        cout<<"           _|_  "<<endl;
        SetCursor(54, 10);
        cout<<"          |___|_ "<<endl;
        SetCursor(54, 11);
        cout<<"-\\_______//__ooo\\_________"<<endl;
        SetCursor(54, 12);
        cout<<" [|                      /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(75000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>70; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 10);
        cout<<"               _ "<<endl;
        SetCursor(54, 11);
        cout<<"-\\_______    ,vo\\_________"<<endl;
        SetCursor(54, 12);
        cout<<" [|      {  /            /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(50000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>80; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 10);
        cout<<"                _ "<<endl;
        SetCursor(54, 11);
        cout<<"-\\_______     ,vo\\_________"<<endl;
        SetCursor(54, 12);
        cout<<" [|      {   /            /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(40000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>80; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 10);
        cout<<"                 _ "<<endl;
        SetCursor(54, 11);
        cout<<"-\\_______      ,vo\\_________"<<endl;
        SetCursor(54, 12);
        cout<<" [|      {    /            /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(40000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>80; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 10);
        cout<<"                  _ "<<endl;
        SetCursor(54, 11);
        cout<<"-\\_______       ,vo\\_________"<<endl;
        SetCursor(54, 12);
        cout<<" [|      {     /            /"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(40000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>80; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 11);
        cout<<"                  _ "<<endl;
        SetCursor(54, 12);
        cout<<"-\\_______       ,vo\\_________"<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(40000); // changed from 250000 to 50000 for testing -Thad
    }
    for (int j=100; j>80; j--)
    {
        clear();
        cout<<"\033["<<0<<"m";
        SetCursor(54, 12);
        cout<<"                  _ "<<endl;
        SetCursor(1, 13);
        cout<<"\033[38;5;"<<21<<"m";
        cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        usleep(50000); // changed from 250000 to 50000 for testing -Thad
    }

    
    cout<<endl<<endl;
    cout<<"\033[38;5;"<<196<<"m";
    SetCursor(44, 17);
    cout<<"---------- Welcome to Battleship! ----------"<<endl<<endl;
    cout<<"\033[38;5;"<<215<<"m";
    cout<<"Rules: "<<endl<<"1. This is a two player game. You are Player 1 and the computer is Player 2."
    <<endl<<"2. When the game starts, you will either manually or randomly place your ships."
    <<endl<<"3. When it is your turn, put in coordinates you would wish to attack, first row, then column."
    <<endl<<"4. If your guess hits, the game will report which ship you hit."
    <<endl<<"5. If you miss, the next player gets to guess."
    <<endl<<"6. First player to sink all of the others ships wins."
    <<endl<<endl<<"Press enter to start the game."<<endl<<endl;
    cout<<"\033["<<0<<"m";
    cout<<"\033[?"<<25<<"h";
}

/**
 * @brief Initializes the game board to all -
 * 
 */
void initializeBoard(char board[][NUM_COLUMNS])
{
    for (int i = 0; i<NUM_ROWS; i++)
    {
        for (int j = 0; j<NUM_COLUMNS; j++)
        {
            board[i][j]='-';
        }
    }
}


/* 
    Added a separate function to display the computer's board,
    since the computer board is displayed from a different cursor position - Joseph
*/


/**
 * @brief displays the player's board
 * 
 * @param board 
 */
void displayPlayerBoard(const char board[][NUM_COLUMNS])
{
    SetCursor(1,1);
    cout << "     Player's Board\n";
    cout<<"   1 2 3 4 5 6 7 8 9 10"<<endl; // changed the row and column names so we can use them with other functions -Thad
    for (int i = 0; i<NUM_ROWS; i++)
    {
        cout<<(static_cast<char>('A'+i))<<"| ";
        for (int j = 0; j<NUM_COLUMNS; j++)
        {
            char displayChar = board[i][j];
            chooseDisplayColor(displayChar);
            cout<<displayChar<<" ";
        }
        cout << "\033[0m";
        cout<<endl;
    }
}

/**
 * @brief displays the board just for my stuff
 * 
 * @param board 
 */
void displayComputerBoard(const char board[][NUM_COLUMNS])
{
    SetCursor(45, 1); //sets board position to the right of player board - Joseph
    cout << "     Computer's Board\n";
    SetCursor(45, 2); //sets board position
    cout<<"   1 2 3 4 5 6 7 8 9 10"<<endl; // changed the row and column names so we can use them with other functions -Thad
    for (int i = 0; i<NUM_ROWS; i++)
    {
        SetCursor(45, 3+i); //sets board position
        cout<<(static_cast<char>('A'+i))<<"| ";
        for (int j = 0; j<NUM_COLUMNS; j++)
        {
            //if element shows the placement of a computer's ship, display a dash in its place to hide the ships from the player - Joseph
            if(board[i][j] == 'C' || board[i][j] == 'B' || board[i][j] == 'R' || board[i][j] == 'S' || board[i][j] == 'D')
            {
                cout << "\033[38;5;"<<27<<"m";  //display dashes as blue
                cout << "- ";
            }
            //otherwise, element can be displayed as normal - Joseph
            else
            {
                char displayChar = board[i][j];
                chooseDisplayColor(displayChar);
                cout<<displayChar<<" ";
            }
            //test code to display computer's ship positions
            // char displayChar = board[i][j];
            // chooseDisplayColor(displayChar);
            // cout<<displayChar<<" ";
        }
        cout << "\033[0m";
        cout<<endl;
    }
}

/**
 * @brief Sets the cursor position
 * 
 * @param x 
 * @param y 
 */
void SetCursor(int x, int y)
{
    cout<< "\033["<<y<<";"<<x<<"H";
}
//What goes in main to work this
// char enter='e';
//     char board[NUM_COLUMNS][NUM_ROWS];
//     welcomeScreen();
//     while (enter !='\n')
//     {
//     cin.get(enter);
//     }
//     initializeBoard(board);
//     displayBoard(board);

    
//     return 0;
// For show ships set to false when player equals two, modify function to cout only - and spaces unless it is a hit marker