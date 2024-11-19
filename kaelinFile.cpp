#include "battleship.h"


bool isWinner(char board[NUM_COLUMNS][NUM_ROWS])
{
//checks for an active ship space

    for (int i = 0; i<NUM_COLUMNS; i++)
    {  
        for (int j=0; j<NUM_ROWS; j++)
        {
            if (board[i][j] == 'C') // represents an undestroyed space with a Carrier position
            {
                return false; // false if there is an active Carrier space
            }
            if (board[i][j] == 'B') // represents an undestroyed space with a Battleship position
            {
                return false; // false if there is an active Battleship space
            }
            if (board[i][j] == 'R') // represents an undestroyed space with a Cruiser position
            {
                return false; // false if there is an active Cruiser space
            }
            if (board[i][j] == 'S') // represents an undestroyed space with a Submarine position
            {
                return false; // false if there is an active Submarine space
            }
            if (board[i][j] == 'D') // represents an undestroyed space with a Destoyer position
            {
                return false; // false if there is an active Destroyer ship space
            }
        }
    }
    return true; // true if there are no active ship spaces

    // experimenting with destroyed ship bool variables to make it more universal
    // if(ship1=false && ship2=false && ship3=false && ship4=false && ship5=false)
    // {
    //     return true;
    // }
    // return false;
}

bool destroyedShip(int remainingShipLength)
{
    if (remainingShipLength==0)
    {
        return true;
    }
    return false;
}


void outputCurrentMove(ofstream &outputFile, int cPlayer, char row, int col, int shipHit, bool shipSunk)
{
    // int currentPlayer=1;
    // int row = 1;
    // int col = 1;

    // int numberOfPlayerHits = 10;
    // int numberOfPlayerMisses = 10;
    // int totalPlayerShots = numberOfPlayerHits+numberOfPlayerMisses;


    // int numberOfComputerHits =30;
    // int numberOfComputerMisses = 50;
    // int totalComputerShots = numberOfComputerHits+numberOfComputerMisses;

    // int shipHit=-1;
    // bool shipSunk=true;

    // string ship = "sub";
    //string ship = "sub";

    // ofstream outputFile;
    // outputFile.open("battleship.log");
    outputFile<<"Player"<<cPlayer<<": ("<<row<<", "<<col<< ") "<<flush;
    if (shipHit != -1)
    {
        outputFile<<" \"hit\"";
        if (shipSunk==true)
        {
            outputFile<<"  Sunk "<<SHIP_NAMES[shipHit];
        }
    }
    else
    {
        outputFile<<" \"miss\"";
    }
    outputFile<<endl;
}

void outputStats(ofstream &outputFile, char player[NUM_ROWS][NUM_COLUMNS], char computer[NUM_ROWS][NUM_COLUMNS])
{
    //hit and miss counter variables
    int numberOfPlayerHits = 0;
    int numberOfPlayerMisses = 0;
    int numberOfComputerHits = 0;
    int numberOfComputerMisses = 0;

    //check every element for both boards
    for(int i = 0; i < NUM_ROWS; i++)
    {
        for(int j = 0; j < NUM_COLUMNS; j++)
        {
            //count player hits
            if(computer[i][j] == 'X')
            {
                numberOfPlayerHits++;
            }
            //count player misses
            if(computer[i][j] == 'M')
            {
                numberOfPlayerMisses++;
            }
            //count computer hits
            if(player[i][j] == 'X')
            {
                numberOfComputerHits++;
            }
            //count computer misses
            if(player[i][j] == 'M')
            {
                numberOfComputerMisses++;
            }
        }
    }

    int totalPlayerShots = numberOfPlayerHits+numberOfPlayerMisses;
    int totalComputerShots = numberOfComputerHits+numberOfComputerMisses;

    //write stats to file
    outputFile<<fixed<<setprecision(0);
    outputFile<<"*** Player1 Stats ***\n";
    outputFile<<"Number of Hits   :   "<<numberOfPlayerHits<<endl;
    outputFile<<"Number of Misses :   "<<numberOfPlayerMisses<<endl;
    outputFile<<"Total Shots      :   "<<totalPlayerShots<<endl;
    outputFile<<fixed<<setprecision(3);
    outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfPlayerHits)/totalPlayerShots<<"%"<<endl;

    outputFile<<endl;
    outputFile<<fixed<<setprecision(0);
    outputFile<<"*** Player2 Stats ***\n";
    outputFile<<"Number of Hits   :   "<<numberOfComputerHits<<endl;
    outputFile<<"Number of Misses :   "<<numberOfComputerMisses<<endl;
    outputFile<<"Total Shots      :   "<<totalComputerShots<<endl;
    outputFile<<fixed<<setprecision(3);
    outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfComputerHits)/totalComputerShots<<"%"<<endl;

    //print stats
    cout<<fixed<<setprecision(0);
    cout<<"*** Player1 Stats ***\n";
    cout<<"Number of Hits   :   "<<numberOfPlayerHits<<endl;
    cout<<"Number of Misses :   "<<numberOfPlayerMisses<<endl;
    cout<<"Total Shots      :   "<<totalPlayerShots<<endl;
    cout<<fixed<<setprecision(3);
    cout<<"Hit/Miss Ratio   :   "<<float(numberOfPlayerHits)/totalPlayerShots<<"%"<<endl;

    cout<<endl;
    cout<<fixed<<setprecision(0);
    cout<<"*** Player2 Stats ***\n";
    cout<<"Number of Hits   :   "<<numberOfComputerHits<<endl;
    cout<<"Number of Misses :   "<<numberOfComputerMisses<<endl;
    cout<<"Total Shots      :   "<<totalComputerShots<<endl;
    cout<<fixed<<setprecision(3);
    cout<<"Hit/Miss Ratio   :   "<<float(numberOfComputerHits)/totalComputerShots<<"%"<<endl;
}
