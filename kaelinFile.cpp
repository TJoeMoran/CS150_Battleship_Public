#include "battleship.h"


bool isWinner(char board[NUM_COLUMNS][NUM_ROWS])
{
//checks for an active ship space

    for (int i = 0; i<NUM_COLUMNS; i++)
    {  
        for (int j=0; j<NUM_ROWS; j++)
        {
            if (board[i][j] == '*') // '*' represents an undestroyed space with a ship position
            {
                return false;
            }
        }
    }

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


void outputCurrentMove()
{

}
void outputStats()
{

}