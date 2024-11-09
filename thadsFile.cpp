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


int main(){
    char placeType=' ';
    int startPlayer=-1,currentPlayer=-1;
    char board[NUM_COLUMNS][NUM_ROWS];  
    superSimpleGameBoard(board);
    srand(time(NULL)); 
    startPlayer = 1;     //1+rand()%2; 
    currentPlayer=startPlayer; 

    cout<<"Player #"<<currentPlayer<<endl;
    slow(50);
    //ship placement m/r 
    cout<< "Would you like to place manually or randomly? (M/R)\n";
    cin>>placeType;
    placeType=toupper(placeType);
    for (int j=0; j<5;j++)
    {
        shipPlacement(currentPlayer,board,placeType);
        //shipChoice =shipType(ship1, ship2, ship3, ship4, ship5, length, currentPlayer);
    }
    if(currentPlayer==1){     //will alternate the players
        currentPlayer=2;
    }else if(currentPlayer==2){
        currentPlayer=1;
    }          
}

void shipPlacement(int player,char board[NUM_COLUMNS][NUM_ROWS],char placeType) //need to add the game board array, and maybe its size (10*10) but could modulate
{
    static int manualNum=0; // this can keep track of what ship we are on, allowing to place all of the ships without needing so many parameters and extra lines.
    int row=0, column=0,shipLength=SHIP_SIZES[manualNum];    
    char col=' ', directionChoice=' '; // wont need ship choice any more
    string garbage1=""; //could remove NUM_COLUMNS and replace with the actual array and size of column/row     wont need shipname anymore
    char up=' ',down=' ',right=' ',left=' ';
    bool choice=false;
    size_t randomDirection=0;

    do 
    {   
        if (placeType=='M'){
            cout<<"Where would you like to start your "<<SHIP_NAMES[manualNum]<<"? (Enter the row number, and then the column letter i.e.(3 j) )\n";
            cin>>row>>col; // if making the game more difficult, can send the row and column back to main as ship 1, ship 2 etc. that way the computer can target them knowingly
            col=toupper(col);
            column = col-'A';
            row--;
            if (column>10||column<0||row>9||row<0){
                cout<< "Error, choose a spot on the board.\n";
                getline(cin,garbage1);
                continue;
            }              
            if (board[row][column]!='*'){
                    cout<< "Error, a ship is already in this spot."<<endl;
                    getline(cin,garbage1);
            }
        }
    }while(board[row][column]!='*');
             
    do  //this loop will display the direction choices and validate the direction chosen by player. directions will be displayed for each valid direction.
    {
        if(player==1&&placeType=='M'){ //could be a better way to implement this code, allowing the choices to be easier
            //bool good_direction= true;
            cout<<"Choose a direction :\n";
            int count=0;
            if (NUM_COLUMNS-row>=shipLength){ //board[i][column] = shipChoice;
                for (int i=0;i<shipLength;i++){
                    if (board[row+i][column]=='*'){
                        count++;
                    }
                }
                if (count==shipLength){
                    cout<<"D) down\n";
                    down='D'; 
                    slow(100); 
                }
            } 
            if (row>=shipLength){
                count=0;

                for (int i=0;i<shipLength;i++){  // by using the same code that allows the ship to be placed, it should improve the validation that the spot is available.
                    if (board[row-i][column] =='*'){
                        count++;
                    }   
                }
                if (count==shipLength){ 
                    cout<<"U) up\n";
                    up='U';
                    slow(100);
                }
            }
            if (NUM_COLUMNS-column>=shipLength){  
                count=0;
                for (int i=0;i<shipLength;i++){   
                    if(board[row][column+i] =='*'){
                        count++;                     
                    }
                }
                if (count==shipLength){ 
                    cout<<"R) right\n";
                    right ='R'; 
                    slow(100);                   
                }
            }
            if (column>=shipLength){
                count=0;
                for (int i=0;i<shipLength;i++){      
                    if (board[row][column-i] =='*'){
                        count++;
                    }
                }
                if (count==shipLength){ 
                    cout<<"L) left\n";
                    left='L';
                    slow(100);
                }
            }
            //if (){ // checks if ship has no directions to go
            //}
            cin>>directionChoice;
            directionChoice=toupper(directionChoice);
        }else{
            slow(100); 
            row = 1+rand()%10;
            column = 1+rand()%10;
            randomDirection =1+rand()%4;

            cout<<"in the comp stuff\n";//   &&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
            cout<< "row is"<<row<<'\n';  //&&&&&&&&&&&&&&&&&
            cout<<"column is "<<column<<'\n';   //&&&&&&&&&&&&&&&&&&        
            cout<<"random direction is "<< randomDirection<<'\n';  //&&&&&&&&&&&&&&&&&&&&
            cout<<"in the comp stuff"<<'\n';//   &&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
            
            slow(100); 
            vector<char>direction; // vector that can be modified to hold the different directions. seemed like a good way to hold the data.
            // the four if statements assign directions to variables, and then get added to the direction vector to be chosen from.
            if (NUM_COLUMNS-row>=shipLength){
                down = 'D';
                direction.push_back('D');
            }
            if (row>=shipLength){
                up='U';
                direction.push_back('U');
            }
            if (NUM_COLUMNS-column>=shipLength){
                right='R';
                direction.push_back('R');
            }
            if (column>=shipLength){
                left='L';
                direction.push_back('L');
            }
            for (;randomDirection>direction.size();randomDirection--){
                cout<<"i think im doing something \n";
                cout<<randomDirection;
            }
            for (int i =0;i<4;i++){ // loop is just to see what is going on &&&&&&&&&&&&&&&&&&&&&&&&&
                cout<<"direction #"<<i<<direction[i]<<'\n';
            }
            cout<<"Final random direction is: "<<randomDirection<<'\n';        
            directionChoice=direction[randomDirection-1];
            // random is working, check for collisions.
        }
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
        for (int i=shipLength;i>0;i--){   
            board[i][column] = SHIP_SYMBOLS[manualNum];
        }
    }else if (directionChoice==down){
        for (int i=row;i<shipLength+row;i++){         // this should be able to save the ships letter to the game board in a specific orientation.
            board[i][column] = SHIP_SYMBOLS[manualNum];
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
    updateGameBoard(board);

    // if (player ==2||(player==1&&placeType=='R')){

    // }
    manualNum++;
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
            slow(10);
        }
        cout <<'|'<<endl;
    }   
    slow(75); 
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
            slow(15);
        }
        cout <<'|'<<endl;
    }    
    slow(75); 
    cout<<endl;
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