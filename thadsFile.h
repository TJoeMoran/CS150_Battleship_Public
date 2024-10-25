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


using namespace std;



char shipType(char &ship1,char &ship2,char &ship3,char &ship4,char &ship5,int &length);
void shipPlacement(char ship,int shipLength);

#endif