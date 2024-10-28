/**
 * @file josephFile.h
 * @author Joseph Moran
 * @brief Declaration file for function prototypes
 * @date 2024-10-27
 */
#ifndef JOSEPHFILE_H
#define JOSEPHFILE_H

#include <iostream>
using namespace std;

//global constants
const int NUM_COLUMNS=10;
const int NUM_ROWS=10;

bool checkShotIsAvailable(char board[][NUM_COLUMNS], int row, int col);
void updateBoard(char array[][NUM_COLUMNS], int row, int col);
bool updateShipSize(int array[][NUM_COLUMNS], char shipSymbol);

#endif