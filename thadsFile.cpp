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
 * We had talked a little bit about making different levels of difficulty for the game, if we wanted to make it more difficult, 
 * one option could be that we limit the amount of shots the player has(maybe indicated by a box that sits next to game board holding shots left)
 * easy = no limit, med = 20 misses, doesn't count hits, hard = 15 misses, doesn't count hits.
 * 
 * We could also increase the difficulty of the computer fighting the player, in easy mode the computer shoots normally, in medium the computer
 * could every seventh shot if the last shot was a miss, it could pull the information from the player inputting their ship, and shoot that spot, 
 * continuing computerN after that, and hard mode where the computer pulls input like in medium but after a few shots (like 3) 
 * 
 */
#include "battleship.h"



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
char shipType(char &ship1,char &ship2,char &ship3,char &ship4,char &ship5,int &length,int player)
{
    char shipChoice=' ';
    if (player==1){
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
            shipChoice=toupper(shipChoice);
            if ('B'!=shipChoice&&'C'!=shipChoice&&'D'!=shipChoice&&'R'!=shipChoice&&'S'!=shipChoice){
                cout<<"Invalid choice, Try again.\n";    
            }
        }while('B'!=shipChoice&&'C'!=shipChoice&&'D'!=shipChoice&&'R'!=shipChoice&&'S'!=shipChoice);   
    }else{
        static int computerNum = 1;
        if (computerNum==1){
            shipChoice='B';
        }else if(computerNum==2){
            shipChoice='C';
        }else if(computerNum==2){
            shipChoice='C';
        }else if(computerNum==2){
            shipChoice='C';
        }else if(computerNum==2){
            shipChoice='C';
        }computerNum++;
    }

    if ('B'==shipChoice){
        ship1=shipChoice;
        length = 4;
    }else if('C'==shipChoice){
        ship2=shipChoice;
        length = 5;
    }else if('D'==shipChoice){
        ship3=shipChoice;
        length = 2;
    }else if('R'==shipChoice){
        ship4=shipChoice;
        length = 3;
    }else if('S'==shipChoice){
        ship5=shipChoice;
        length = 3;
    }       
    return shipChoice;
}


void shipPlacement(char ship,int shipLength,int player,char board[NUM_COLUMNS][NUM_ROWS]) //need to add the game board array, and maybe its size (10*10) but could modulate
{
    int row,arrayLength=10,randomDirection=0; 
    char col, directionChoice; 
    string shipName; //could remove arrayLength and replace with the actual array and size of column/row
    char up=' ',down=' ',right=' ',left=' ',placeType;
    bool choice=false;

    cout<< "Would you like to place manually or randomly? (M/R)\n";
    cin>>placeType;
    placeType=toupper(placeType);  
     

    if ('B'==ship){
        shipName = "Battleship";
    }else if ('C'==ship){
        shipName = "Carrier";
    }else if ('D'==ship){
        shipName = "Destroyer";
    }else if ('R'==ship){
        shipName = "Cruiser";
    }else if ('S'==ship){
        shipName = "Submarine";
    }

    cout<<"Where would you like to start your "<<shipName<<"? (Enter the row number, and then the column letter i.e.(3 j) )\n";
    cin>>row>>col; // if making the game more difficult, can send the row and column back to main as ship 1, ship 2 etc. that way the computer can target them knowingly
    col=toupper(col);
    if (player==2||(player==1&&placeType=='R')){
        row = 1+rand()%10;
        col = static_cast<char>(65+rand()%10);
        randomDirection =1+rand()%4;
    }             
    do  //this loop will display the direction choices and validate the direction chosen by player. directions will be displayed for each valid direction.
    {
        if(player==1&&placeType=='M'){
            cout<<"Choose a direction :\n";
            if (arrayLength-(row-1)>=shipLength){
            cout<<"D) down\n";
            down='D';
            }
            if (row>=shipLength){
                cout<<"U) up\n";
                up='U';
            }
            if (arrayLength-(col-'A')>=shipLength){
                cout<<"R) right\n";
                right ='R';
            }
            if ((col-'@')>=shipLength){
                cout<<"L) left\n";
                left='L';
            }  
        }else{
            if (arrayLength-(row-1)>=shipLength){
                down='D';
            }
            if (row>=shipLength){
                up='U';
            }
            if (arrayLength-(col-'A')>=shipLength){
                right ='R';
            }
            if ((col-'@')>=shipLength){
                left='L';
            }
        }
        cin>>directionChoice;
        directionChoice=toupper(directionChoice);
        for (int i=0; i<5;i++){   //the validation checker, if they didn't choose a valid direction, then the loop will iterate until they do.
            if ((directionChoice==down||directionChoice==up||directionChoice==left||directionChoice==right)&&directionChoice!=' '){
                choice = true;
                break;
            }
        }
        if (!choice){
            cout<<"Error, enter a valid direction."<<endl;
        }
    }while (!choice);
    cout<<endl;


    


    //access the array to put starting position

    if (directionChoice==up){
        for (int i=shipLength;i>0;i--){   
            board[i][col-'A'] = ship;
        }
    }else if (directionChoice==down){
        for (int i=row;i<shipLength;i++){         // this should be able to save the ships letter to the game board in a specific orientation.
            board[i][col-'A'] = ship;
        }
            
    }else if (directionChoice==right){
        for (int i=0;i<shipLength;i++){   
            board[row+1][col-'A'+i] = ship;
        }
    }else if (directionChoice==left){
        for (int i=0;i<shipLength;i++){   
            board[row+1][col-'A'-i] = ship;
        }
    }
    updateGameBoard(board);

    if (player ==2||(player==1&&placeType=='R')){

    }
    // write the code to randomely place the ships for everyone else to be able to use my stuff for now


}

void superSimpleGameBoard(char board[NUM_COLUMNS][NUM_ROWS])
{
    for (int i=0;i<NUM_COLUMNS;i++){
        for (int j=0;j<NUM_ROWS;j++){
            board[i][j]='*';
        }
    }
        cout<<"    A B C D E F G H I J\n";
    for (int i=0;i<NUM_COLUMNS;i++)
    {
        cout<<left<<setw(2)<<i+1<<"| ";
        for (int j=0;j<NUM_ROWS;j++)
        {
            cout<<board[i][j]<<' ';
        }
        cout <<'|'<<endl;
    }    
    cout<<endl;
    // cout<<"  -----------------------\n";
}

void updateGameBoard(char board[NUM_COLUMNS][NUM_ROWS])
{
            cout<<"    A B C D E F G H I J\n";
    for (int i=0;i<NUM_COLUMNS;i++)
    {
        cout<<left<<setw(2)<<i+1<<"| ";
        for (int j=0;j<NUM_ROWS;j++)
        {
            cout<<board[i][j]<<' ';
        }
        cout <<'|'<<endl;
    }    
    cout<<endl;
}



/**
 * Personal notes:
 * 
 * I would like to make the ship choice be that a user enters a starting position,
 * and then is given a direction choice to pick where the rest of the ship goes.
 * 
 * -----I will need an array similar to the tic tac toe, just 10 * 10. I'll make a super quick one to work with so i can do ship placement.
 * i will need the type of ship as part of an argument so that i can check how far away the ship needs to be from a side to place it in that direction.
 * Send in each ship with reference to the main and then call the function with each ship variable, run with the chosens ships missing from the list to choose from
 * 
 */