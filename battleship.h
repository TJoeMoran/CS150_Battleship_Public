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
#include <cstdlib>
#include <iomanip>
// the two below are to help slow down terminal output, trying to see something - Thad
#include <thread>
#include <chrono>
using namespace std;

//global constants
const int NUM_COLUMNS=10;
const int NUM_ROWS=10;
const int NUM_SHIPS = 5;

//ships' information in 3 parallel arrays
const string SHIP_NAMES[] = {"carrier", "battleship", "cruiser", "submarine", "destroyer"};
const char SHIP_SYMBOLS[] = {'C', 'B', 'R', 'S', 'D'};
const int SHIP_SIZES[] = {5, 4, 3, 3, 2};

//Thad's functions
void shipChoice();
char shipType(char &ship1,char &ship2,char &ship3,char &ship4,char &ship5,int &length,int player);
void shipPlacement(char ship,int shipLength,int player,char board[NUM_COLUMNS][NUM_ROWS],char &ship1,char &ship2,char &ship3,char &ship4,char &ship5);
void superSimpleGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);
void updateGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);
void slow(int speed);

//Joseph's functions
bool checkShotIsAvailable(char boardArray[][NUM_COLUMNS], char row, int col);
int updateBoard(char boardArray[][NUM_COLUMNS], char row, int col);
bool updateShipSize(int shipSizeArray[], int num);
// void placeShips(char boardArray[NUM_ROWS][NUM_COLUMNS]);
// void initializeBoard(char boardArray[NUM_ROWS][NUM_COLUMNS]);
// void displayBoard1(char boardArray[NUM_ROWS][NUM_COLUMNS]);

//Luke's functions
void welcomeScreen();
void initializeBoard(char board[][NUM_COLUMNS]);
void displayBoard(const char board[][NUM_COLUMNS]);

//Kaelin's functions
bool isWinner(char board[NUM_COLUMNS][NUM_ROWS]);
void outputCurrentMove();
void outputStats();
bool destroyedShip(int remainingShipLength);

#endif