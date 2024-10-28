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

bool checkShotIsAvailable(char array[], int arraySize, int row, int col);
void updateBoard(char array[], int arraySize, int row, int col);
bool updateShipSize(int array[], int arraySize, char shipSymbol);

#endif