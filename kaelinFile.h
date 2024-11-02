#ifndef KAELINFILE_H
#define KAELINFILE_H
#include <iostream>
using namespace std;

const int NUM_ROWS = 10;  // number of rows on board
const int NUM_COLS = 10; // number of columns on board
bool isWinner(char board[NUM_COLS][NUM_ROWS]);
void outputCurrentMove();
void outputStats();
bool destroyedShip(int remainingShipLength);


#endif