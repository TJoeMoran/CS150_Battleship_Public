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

#ifndef THADSFILE_H
#define THADSFILE_H

#include <iostream>
#include <cstdlib>
#include <iomanip>


using namespace std;
const int NUM_COLUMNS=10;
const int NUM_ROWS=10;


char shipType(char &ship1,char &ship2,char &ship3,char &ship4,char &ship5,int &length,int player);
void shipPlacement(char ship,int shipLength,int player,char board[NUM_COLUMNS][NUM_ROWS]);
void superSimpleGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);
void updateGameBoard(char board[NUM_COLUMNS][NUM_ROWS]);

#endif