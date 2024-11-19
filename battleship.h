/**
 * @file thads_file.h
 * @author Thad Selby ()
 * @brief 
 * @version 0.1
 * @date 2024-10-25
 * 
 * @copyright Copyright (c) 2024
 * 
 */

#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <vector>
// the two below are to help slow down terminal output, trying to see something - Thad
#include <thread>
#include <chrono>
using namespace std;

//global constants
const int NUM_COLUMNS=10;
const int NUM_ROWS=10;
const int NUM_SHIPS = 5;
const int NUM_PLAYERS = 2;

//ships' information in 3 parallel arrays
const string SHIP_NAMES[] = {"carrier", "battleship", "cruiser", "submarine", "destroyer"};
const char SHIP_SYMBOLS[] = {'C', 'B', 'R', 'S', 'D'};
const int SHIP_SIZES[] = {5, 4, 3, 3, 2};

//Thad's functions
void shipChoice();
void manualShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]);
void randomShipPlacement(char board[NUM_COLUMNS][NUM_ROWS]);
void superSimpleGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);
void updateGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);
void slow(int speed);

//Joseph's functions
void refreshBoards(char playerArray[][NUM_COLUMNS], char computerArray[][NUM_COLUMNS]);
void chooseDisplayColor(char d);
bool checkShotIsAvailable(char boardArray[][NUM_COLUMNS], char row, int col);
int updateBoardIfHit(char boardArray[][NUM_COLUMNS], char row, int col);
bool updateShipSize(int shipSizeArray[], int num);

//Luke's functions
void welcomeScreen();
void initializeBoard(char board[][NUM_COLUMNS]);
void displayPlayerBoard(const char board[][NUM_COLUMNS]);
void displayComputerBoard(const char board[][NUM_COLUMNS]);
void SetCursor(int x, int y);

//Kaelin's functions
bool isWinner(char board[NUM_COLUMNS][NUM_ROWS]);
void outputCurrentMove(ofstream &outputFile, int cPlayer, char row, int col, int shipHit, bool shipSunk);
void outputStats(ofstream &outputFile, char player[NUM_ROWS][NUM_COLUMNS], char computer[NUM_ROWS][NUM_COLUMNS]);
bool destroyedShip(int remainingShipLength);

#endif