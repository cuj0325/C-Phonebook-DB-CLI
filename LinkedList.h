#pragma once
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define LEN 32
#define MAX_SPACE 256

#define CHECK_MEMORY(ptr)                                     \
    do                                                        \
    {                                                         \
        if ((ptr) == NULL)                                    \
        {                                                     \
            fprintf(stderr, "Error: Insufficeint Memory.\n"); \
            exit(EXIT_FAILURE);                               \
        }                                                     \
    } while (0)

typedef struct Data
{
    char name[LEN];
    char phone[LEN];
    unsigned int age;
} Data;

typedef struct Node *pLink;

typedef struct Node
{
    void *pCache;
    unsigned int offset;
    unsigned int dataSize;
    char *Key;
    bool bNew;
    pLink pNext;
    pLink pPrev;
} Node;

typedef struct List
{
    Node *pDummyHead;
    Node *pDummyTail;
    unsigned int size;
} List;

List *CreateLinkedList();
Data *CreateData(const char *pNewName, const char *pNewPhone, const unsigned int pNewAge);
Node *CreateNode(Data *pData, bool bNew, unsigned int offset);

char *GetKey(Node *pNode);
void InsertNodeToList(List *pList, Node *pNode);

Node *SearchDataFromList(List *pList, const char *KeyToSearch);
Data *RemoveNodeFromList(List *pList, const char *KeyToRemove);

void SortList(List *pList);
void QuickSortList(List *pList, Node *pStart, Node *pEnd);
Node *PartitionList(List *pList, Node *pStart, Node *pEnd);
void SwapData(Node *pNode1, Node *pNode2);
bool IsLeftOrSame(List *pList, Node *pNode1, Node *pNode2);

void ChangeData(Node *pNode, const char *pPhoneToChange);

bool IsEmptyList(List *pList);
bool IsFullList(List *pList);

void PrintList(List *pList);
void PrintData(Data *pData);

void ReleaseList(List *pList);