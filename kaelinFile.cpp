/**
 * @file kaelinFile.cpp
 * @author Kaelin Haler
 * @brief Function Definition File
 * @date 2024-10-26
 */
#include "battleship.h"


/**
 * @brief Returns whether a player has won the game, checking to see if there are any active ship spaces.
 *        If there are no active ship spaces, returns true, declaring a winner.
 * 
 * @param board each 2d array / player board
 * @return true If the game has been won by a player
 * @return false If the game has not yet been won by either player
 */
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
}


/**
 * @brief Writes each player's shots into the battleship.log file, noting if they miss, hit, and sink a ship
 * 
 * @param outputFile Battleship.log file written to
 * @param cPlayer Current player
 * @param row Row letters in the 2d array
 * @param col Column number in the 2d array
 * @param shipHit Checks if a ship was hit
 * @param shipSunk Checks if the ship was sunk
 */
void outputCurrentMove(ofstream &outputFile, int cPlayer, char row, int col, int shipHit, bool shipSunk)
{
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


/**
 * @brief Writes the ending information and stats to the battleship.log file
 * 
 * @param outputFile File being written to
 * @param player Player board 2d array
 * @param computerComputer board 2d array
 */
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

    //caluculates total shots for player and computer
    int totalPlayerShots = numberOfPlayerHits+numberOfPlayerMisses;
    int totalComputerShots = numberOfComputerHits+numberOfComputerMisses;

    //write stats to file (player 1)
    outputFile<<fixed<<setprecision(0);
    outputFile<<"*** Player1 Stats ***\n";
    outputFile<<"Number of Hits   :   "<<numberOfPlayerHits<<endl;
    outputFile<<"Number of Misses :   "<<numberOfPlayerMisses<<endl;
    outputFile<<"Total Shots      :   "<<totalPlayerShots<<endl;
    outputFile<<fixed<<setprecision(3);
    outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfPlayerHits)/totalPlayerShots<<"%"<<endl;
    //(player 2)
    outputFile<<endl;
    outputFile<<fixed<<setprecision(0);
    outputFile<<"*** Player2 Stats ***\n";
    outputFile<<"Number of Hits   :   "<<numberOfComputerHits<<endl;
    outputFile<<"Number of Misses :   "<<numberOfComputerMisses<<endl;
    outputFile<<"Total Shots      :   "<<totalComputerShots<<endl;
    outputFile<<fixed<<setprecision(3);
    outputFile<<"Hit/Miss Ratio   :   "<<float(numberOfComputerHits)/totalComputerShots<<"%"<<endl;

    //print stats (player 1)
    cout<<fixed<<setprecision(0);
    cout<<"*** Player1 Stats ***\n";
    cout<<"Number of Hits   :   "<<numberOfPlayerHits<<endl;
    cout<<"Number of Misses :   "<<numberOfPlayerMisses<<endl;
    cout<<"Total Shots      :   "<<totalPlayerShots<<endl;
    cout<<fixed<<setprecision(3);
    cout<<"Hit/Miss Ratio   :   "<<float(numberOfPlayerHits)/totalPlayerShots<<"%"<<endl;
    //(player 2)
    cout<<endl;
    cout<<fixed<<setprecision(0);
    cout<<"*** Player2 Stats ***\n";
    cout<<"Number of Hits   :   "<<numberOfComputerHits<<endl;
    cout<<"Number of Misses :   "<<numberOfComputerMisses<<endl;
    cout<<"Total Shots      :   "<<totalComputerShots<<endl;
    cout<<fixed<<setprecision(3);
    cout<<"Hit/Miss Ratio   :   "<<float(numberOfComputerHits)/totalComputerShots<<"%"<<endl;
}
