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


void outputCurrentMove(ofstream &outputFile, int cPlayer, char row, int col, int shipHit, bool shipSunk, bool winner)
{
    // int currentPlayer=1;
    // int row = 1;
    // int col = 1;

    int numberOfPlayerHits = 10;
    int numberOfPlayerMisses = 10;
    int totalPlayerShots = numberOfPlayerHits+numberOfPlayerMisses;


    int numberOfComputerHits =30;
    int numberOfComputerMisses = 50;
    int totalComputerShots = numberOfComputerHits+numberOfComputerMisses;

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

void outputStats(ofstream *outputFile)
{
    // int currentPlayer=1;

    int numberOfHits1 = 10;
    int numberOfMisses1 = 111;
    int totalShots1 = numberOfHits1+numberOfMisses1;

    int numberOfHits2 =30;
    int numberOfMisses2 = 50;
    int totalShots2 = numberOfHits2+numberOfMisses2;

    // bool winner=true;
    // ofstream outputFile;
    // outputFile.open("battleship.log");
        // if(winner==true)//bool isWinner 
        // {
            *outputFile<<fixed<<setprecision(0);
            //*outputFile<<"Player"<<currentPlayer<<" wins!\n";

            *outputFile<<"*** Player1 Stats ***\n";
            *outputFile<<"Number of Hits   :   "<<numberOfHits1<<endl;
            *outputFile<<"Number of Misses :   "<<numberOfMisses1<<endl;
            *outputFile<<"Total Shots      :   "<<totalShots1<<endl;
            *outputFile<<fixed<<setprecision(3);
            *outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfHits1)/totalShots1<<"%"<<endl;

            *outputFile<<endl;
            *outputFile<<fixed<<setprecision(0);
            *outputFile<<"*** Player2 Stats ***\n";
            *outputFile<<"Number of Hits   :   "<<numberOfHits2<<endl;
            *outputFile<<"Number of Misses :   "<<numberOfMisses2<<endl;
            *outputFile<<"Total Shots      :   "<<totalShots2<<endl;
            *outputFile<<fixed<<setprecision(3);
            *outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfHits2)/totalShots2<<"%"<<endl;
        // }

}
