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
 * @brief manually places the ships (must be called once for each ship)
 * 
 * @param board  player board array
 */
void manualShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]) //need to add the game board array, and maybe its size (10*10) but could modulate
{
    static int manualNum=0; // this can keep track of what ship we are on, allowing to place all of the ships without needing so many parameters and extra lines.
    int column=0, row=0,shipLength=SHIP_SIZES[manualNum];    
    char initialRow=' ', directionChoice=' '; // wont need ship choice any more
    string garbage1=""; //could remove NUM_rowS and replace with the actual array and size of row/column     wont need shipname anymore
    char up=' ',down=' ',right=' ',left=' ';
    bool choice=false;
    int directionPossible=0; 
    do{ 
        do{   
            cout<<"Where would you like to start your "<<SHIP_NAMES[manualNum]<<"? (Enter the row letter, and then the column number i.e.(b 4) )"<<endl;
            cin>>initialRow>>column; // if making the game more difficult, can send the column and row back to main as ship 1, ship 2 etc. that way the computer can target them knowingly
            initialRow=toupper(initialRow);
            row = initialRow-'A';
            column--;
            if (row>9||row<0||column>9||column<0){
                cout<< "Error, choose a spot on the board."<<endl;
                getline(cin,garbage1);
                continue;
            }              
            if (board[row][column]!='-'){
                    cout<< "Error, a ship is already in this spot."<<endl;
                    getline(cin,garbage1);
            }
        }while(board[row][column]!='-'||garbage1!="");
      
        //this section below will display the direction choices and validate the direction chosen by player. directions will be displayed for each valid direction.  
                  
        int count=0;
        if (NUM_ROWS-(row)>=shipLength){ //board[i][row] = shipChoice;
            for (int i=0;i<shipLength;i++){
                if (board[row+i][column]=='-'){
                    count++;
                }
            }
            if (count==shipLength){
                cout<<"D) down\n";
                down='D'; 
                directionPossible++;
                usleep(1000); 
            }
        } 
        if ((row+1)>=shipLength){
            count=0;
            for (int i=0;i<shipLength;i++){  // by using the same code that allows the ship to be placed, it should improve the validation that the spot is available.
                if (board[row-i][column] =='-'){
                    count++;
                }   
            }
            if (count==shipLength){ 
                cout<<"U) up\n";
                up='U';   
                directionPossible++;             
                usleep(1000);
            }
        }
        if (NUM_COLUMNS-column>=shipLength){  
            count=0;
            for (int i=0;i<shipLength;i++){   
                if(board[row][column+i] =='-'){
                    count++;                     
                }
            }
            if (count==shipLength){ 
                cout<<"R) right\n";
                right ='R'; 
                directionPossible++; 
                usleep(1000);                   
            }
        }
        if ((column+1)>=shipLength){
            count=0;
            for (int i=0;i<shipLength;i++){      
                if (board[row][column-i] =='-'){
                    count++;
                }
            }
            if (count==shipLength){ 
                cout<<"L) left\n";
                left='L';
                directionPossible++; 
                usleep(1000);
            }
        }

        if (directionPossible==0)// checks if ship has no directions to go
        { 
            cout<< "Please choose a different space, there are no available directions\n";
            continue;
        }
        cout<<"Choose a direction :\n"; 
        if(directionPossible!=0){
            cin>>directionChoice;
            directionChoice=toupper(directionChoice);            

            if ((directionChoice==down||directionChoice==up||directionChoice==left||directionChoice==right)&&directionChoice!=' '){
                choice = true;
            }    
            if (!choice){
                cout<<"Error, enter a valid direction."<<endl;
            }            
        }
    }while(!choice||directionPossible==0);
    cout<<endl;//access the array to put starting position
    if (directionChoice==up){
        for (int i=0;i<shipLength;i++){   
            board[row-i][column] = SHIP_SYMBOLS[manualNum];
        }
    }else if (directionChoice==down){
        for (int i=0;i<shipLength;i++){         // this should be able to save the ships letter to the game board in a specific orientation.
            board[row+i][column] = SHIP_SYMBOLS[manualNum];
        }       
    }else if (directionChoice==right){
        for (int i=0;i<shipLength;i++){   
            board[row][column+i] = SHIP_SYMBOLS[manualNum];
        }
    }else if (directionChoice==left){
        for (int i=0;i<shipLength;i++){   
            board[row][column-i] = SHIP_SYMBOLS[manualNum];
        }
    }
    manualNum++;
    system("clear");
}

/**
 * @brief randomly places all ships
 * 
 * @param board  computer or player board array
 */
void randomShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]){
    int column=0, row=0;    // column and row for ship placement
    char directionChoice=' ';   //picking the direction for ship placement
    size_t randomDirection;   //used to assign direction from the direction vector
    char up=' ',down=' ',right=' ',left=' ';  // if the directions get filled with their letter, it will allow that direction to be chosen for random
    int count=0;    
    vector<char>direction; // vector that can be modified to hold the different directions. seemed like a good way to hold the data. used for random functionality    
    
    for(int j = 0; j < NUM_SHIPS; j++)
    {
        randomDirection = 0;
        int shipLength=SHIP_SIZES[j];
        while(true){
            column = rand()%10; 
            row = rand()%10;
            if(board[row][column] == '-'){
                break;
            }else{
                cout<<"There was an issue with the first spot, choosing another spot."<<endl;
            }
        }
        if (NUM_ROWS-row>=shipLength){ 
            for (int i=0;i<shipLength;i++){
                if (board[row+i][column]=='-'){
                    count++;
                }
            }
            if (count==shipLength){
                direction.push_back('D');
                down='D'; 
            }
        } 
        if ((row+1)>=shipLength){
            count=0;
            for (int i=0;i<shipLength;i++){ 
                if (board[row-i][column] =='-'){
                    count++;
                }   
            }
            if (count==shipLength){ 
                direction.push_back('U');
                up='U';                
            }
        }
        if (NUM_COLUMNS-column>=shipLength){  
            count=0;
            for (int i=0;i<shipLength;i++){   
                if(board[row][column+i] =='-'){
                    count++;                     
                }
            }
            if (count==shipLength){ 
                direction.push_back('R');
                right ='R';                 
            }
        }
        if ((column+1)>=shipLength){
            count=0;
            for (int i=0;i<shipLength;i++){      
                if (board[row][column-i] =='-'){
                    count++;
                }
            }
            if (count==shipLength){ 
                direction.push_back('L');
                left='L';
            }
        } 
        if(direction.size() == 0){
            cout << "No possible direction found!!!\n";
            continue;
        }
        if(direction.size() > 1){
            randomDirection = rand()%direction.size(); 
        }
        directionChoice=direction[randomDirection]; 

        if (directionChoice==up){
            for (int i=0;i<shipLength;i++){   
                board[row-i][column] = SHIP_SYMBOLS[j];
            }
        }else if (directionChoice==down){
            for (int i=0;i<shipLength;i++){         // this should be able to save the ships letter to the game board in a specific orientation.
                board[row+i][column] = SHIP_SYMBOLS[j];
            }       
        }else if (directionChoice==right){
            for (int i=0;i<shipLength;i++){   
                board[row][column+i] = SHIP_SYMBOLS[j];
            }
        }else if (directionChoice==left){
            for (int i=0;i<shipLength;i++){   
                board[row][column-i] = SHIP_SYMBOLS[j];
            }
        }
        direction.clear();  //clears the vector for re-use
    }
    system("clear");  //clears the terminal for a clean look at the game boards, declutters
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