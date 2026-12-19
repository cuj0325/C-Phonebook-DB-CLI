#pragma once

#include <stdio.h>

#include "LinkedList.h"
#include "File.h"

typedef enum MENU
{
    EXIT = 0,
    ADD,
    REMOVE,
    SEARCH,
    EDIT,
    SORT,
    PRINT
} MENU;

void WaitForAnyKey(void);
void ClearTerminalScreen(void);

int ReadDigitImmediate(unsigned int *out_value);
void PrintMenuBar(void);

int ReadMenuOptionImmediate();

void InterFace(List *pList);
void AddUser(List *pList);
void RemoveUser(List *pList);
void SearchUser(List *pList);
void EditUser(List *pList);
void SortUserByAge(List *pList);
void PrintUser(List *pList);

void PrintIntroBanner(void);