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


// int main(){
//     char placeType=' ';
//     int startPlayer=-1,currentPlayer=-1;
//     char board[NUM_rowS][NUM_columnS];  
//     superSimpleGameBoard(board);
//     srand(time(NULL)); 
//     startPlayer = 1;     //1+rand()%2; 
//     currentPlayer=startPlayer; 

//     cout<<"Player #"<<currentPlayer<<endl;
//     slow(50);
//     //ship placement m/r 
//     cout<< "Would you like to place manually or randomly? (M/R)\n";
//     cin>>placeType;
//     placeType=toupper(placeType);
//     for (int j=0; j<5;j++)
//     {
//         shipPlacement(currentPlayer,board,placeType);
//         //shipChoice =shipType(ship1, ship2, ship3, ship4, ship5, length, currentPlayer);
//     }
//     if(currentPlayer==1){     //will alternate the players
//         currentPlayer=2;
//     }else if(currentPlayer==2){
//         currentPlayer=1;
//     }          
// }

void manualShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]) //need to add the game board array, and maybe its size (10*10) but could modulate
{
    static int manualNum=0; // this can keep track of what ship we are on, allowing to place all of the ships without needing so many parameters and extra lines.
    int column=0, row=0,shipLength=SHIP_SIZES[manualNum];    
    char initialRow=' ', directionChoice=' '; // wont need ship choice any more
    string garbage1=""; //could remove NUM_rowS and replace with the actual array and size of row/column     wont need shipname anymore
    char up=' ',down=' ',right=' ',left=' ';
    bool choice=false;
    do 
    {   
        cout<<"Where would you like to start your "<<SHIP_NAMES[manualNum]<<"? (Enter the row letter, and then the column number i.e.(b 4) )"<<endl;
        cin>>initialRow>>column; // if making the game more difficult, can send the column and row back to main as ship 1, ship 2 etc. that way the computer can target them knowingly
        initialRow=toupper(initialRow);
        row = initialRow-'A';
        if (initialRow==100000000){cout<<"have a nice day";} // just to get compiler to not complain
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
             
    do  //this loop will display the direction choices and validate the direction chosen by player. directions will be displayed for each valid direction.
    {
        cout<<"Choose a direction :\n";            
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
                //slow(100); 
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
                //slow(100);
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
                slow(100);                   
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
                slow(100);
            }
        }

        // //if (directionPossible==0)// checks if ship has no directions to go
        // //{ 
        //     cout<< "Please choose a different space, there are no available directions\n";
        // //}


        cin>>directionChoice;
        directionChoice=toupper(directionChoice);            
        ///////////////////////////////////////////////////////////////
        
        // random is working, check for collisions.
        // need a way to choose a random direction, can implement the directions into a vector, then choose a number that corresponds
        if ((directionChoice==down||directionChoice==up||directionChoice==left||directionChoice==right)&&directionChoice!=' '){
            choice = true;
        }    
        if (!choice){
            cout<<"Error, enter a valid direction."<<endl;
        }
    //// still am getting incorrect placement when upper right corner has a lot of ships and wanting to place in 1 a, could be an issue with the general top left board or maybe the collisions are still a problem.
    }while (!choice);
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
    //displayPlayerBoard(board); //may be better to redisplay the board in main

    // if (player ==2||(player==1&&placeType=='R')){

    // }
    manualNum++;
    system("clear");
    // write the code to randomely place the ships for everyone else to be able to use my stuff for now
}

void superSimpleGameBoard(char board[NUM_COLUMNS][NUM_ROWS])
{
    for (int i=0;i<NUM_COLUMNS;i++){
        for (int j=0;j<NUM_ROWS;j++){
            board[i][j]='-';
        }
    }
        cout<<"    1 2 3 4 5 6 7 8 9 10\n";
    for (int i=0;i<NUM_COLUMNS;i++)
    {
        cout<<left<<setw(2)<<i+1<<"| ";
        for (int j=0;j<NUM_ROWS;j++)
        {
            cout<<board[i][j]<<' ';
            slow(10);
        }
        cout <<'|'<<endl;
    }   
    slow(75); 
    cout<<endl;
    // cout<<"  -----------------------\n";
}

void updateBoardWithShips(char board[NUM_COLUMNS][NUM_ROWS])
{
            cout<<"    A B C D E F G H I J\n";
    for (int i=0;i<NUM_COLUMNS;i++)
    {
        cout<<left<<setw(2)<<i+1<<"| ";
        for (int j=0;j<NUM_ROWS;j++)
        {
            cout<<board[i][j]<<' ';
            slow(15);
        }
        cout <<'|'<<endl;
    }    
    slow(75); 
    cout<<endl;
}

void randomShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]){
    //static int manualNum=0; //caused issue when function was called for both players - converted to for loop - Joseph
    int column=0, row=0;    
    char directionChoice=' ';
    size_t randomDirection;
    char up=' ',down=' ',right=' ',left=' ';
    int count=0;    
    vector<char>direction; // vector that can be modified to hold the different directions. seemed like a good way to hold the data. used for random functionality    
    
    for(int j = 0; j < NUM_SHIPS; j++)
    {
        randomDirection = 0;
        int shipLength=SHIP_SIZES[j];
        while(true) 
        {
            column = rand()%10;  // 11/14 - check that the ships arent at the end of the array/past it, either by setting the end of the array value and making sure that we are smaller, or by saying that if row<0||row>9
            row = rand()%10;
            //randomDirection =1+rand()%4;
            if(board[row][column] == '-')
            {
                break;
            }
            else
            {
                cout<<"There was an issue with the first spot, choosing another spot."<<endl;
            }
        }//while(board[row][column]!='-');

        if (NUM_ROWS-row>=shipLength){ //board[i][row] = shipChoice;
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
            for (int i=0;i<shipLength;i++){  // by using the same code that allows the ship to be placed, it should improve the validation that the spot is available.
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

        // if (randomDirection>direction.size()){ // sets the size of the random no larger than the vector size.
        //     randomDirection=direction.size();
        // }
        if(direction.size() == 0)
        {
            cout << "No possible direction found!!!\n";
        }
        if(direction.size() > 1)
        {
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
        //manualNum++;
    
        //clear direction vector after each ship
        direction.clear();
    }
    system("clear");
}

void slow(int speed){
    this_thread::sleep_for(chrono::milliseconds(speed)); 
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