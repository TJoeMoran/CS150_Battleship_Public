/**
 * @file thads_file.cpp
 * @author Thad Selby ()
 * @brief 
 * @version 0.1
 * @date 2024-10-25
 * 
 * @copyright Copyright (c) 2024
 * I have the ship placement functions that i need to carry out, the who goes first function,
 * 
 * I plan to just use the a.out as the executable
 * 
 * at the bottom of my file, I have another notes section. This is personal notes, so please don't change them,
 * you are welcome to look at them, just don't change them please.
 *
 */
#include "thadsFile.h"



/**
 * @brief Asks the user for a ship choice and then checks if the choice is valid
 * 
 * @param ship1 
 * @param ship2 
 * @param ship3 
 * @param ship4 
 * @param ship5 
 * @param length length of the ship
 * @return the ship type to main.
 */
char shipType(char &ship1,char &ship2,char &ship3,char &ship4,char &ship5,int &length)
{
    char shipChoice=' ';
    do
    {
        cout<<"Choose a ship, choices are: \n";
        if (ship1!='B'){
            cout<<"B) Battleship - length 4\n";
        }
        if (ship2!='C'){
            cout<<"C) Carrier - length 5\n";
        }
        if (ship3!='D'){
            cout<<"D) Destroyer - length 2\n";
        }
        if (ship4!='R'){
            cout<<"R) Cruiser - length 3\n";
        }
        if (ship5!='S'){
            cout<<"S) Submarine - length 3\n";
        }
        cout<<"";
        cin>>shipChoice;
        if ('B'!=toupper(shipChoice)&&'C'!=toupper(shipChoice)&&'D'!=toupper(shipChoice)&&'R'!=toupper(shipChoice)&&'S'!=toupper(shipChoice)){
            cout<<"Invalid choice, Try again.\n";    
        }
    }while('B'!=toupper(shipChoice)&&'C'!=toupper(shipChoice)&&'D'!=toupper(shipChoice)&&'R'!=toupper(shipChoice)&&'S'!=toupper(shipChoice));   
    if ('B'==toupper(shipChoice)){
        ship1=toupper(shipChoice);
        length = 4;
    }else if('C'==toupper(shipChoice)){
        ship2=toupper(shipChoice);
        length = 5;
    }else if('D'==toupper(shipChoice)){
        ship3=toupper(shipChoice);
        length = 2;
    }else if('R'==toupper(shipChoice)){
        ship4=toupper(shipChoice);
        length = 3;
    }else if('S'==toupper(shipChoice)){
        ship5=toupper(shipChoice);
        length = 3;
    }       
    return shipChoice;
}

void shipPlacement(char ship,int shipLength)
{
    
}





/**
 * Personal notes:
 * 
 * I would like to make the ship choice be that a user enters a starting position,
 * and then is given a direction choice to pick where the rest of the ship goes.
 * 
 * I will need an array similar to the tic tac toe, just 10 * 10. I'll make a super quick one to work with so i can do ship placement.
 * i will need the type of ship as part of an argument so that i can check how far away the ship needs to be from a side to place it in that direction.
 * Send in each ship with reference to the main and then call the function with each ship variable, run with the chosens ships missing from the list to choose from
 * 
 */