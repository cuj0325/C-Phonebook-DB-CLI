#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "LinkedList.h"

#define ANSI_RESET "\033[0m"
#define ANSI_BOLD "\033[1m"
#define ANSI_CYAN "\033[36m"
#define ANSI_GREEN "\033[32m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_DIM "\033[2m"

List *CreateLinkedList()
{
    List *pNewList = (List *)malloc(sizeof(List));
    CHECK_MEMORY(pNewList);

    pNewList->pDummyHead = (Node *)malloc(sizeof(Node));
    CHECK_MEMORY(pNewList->pDummyHead);
    pNewList->pDummyTail = (Node *)malloc(sizeof(Node));
    CHECK_MEMORY(pNewList->pDummyTail);

    pNewList->pDummyHead->pNext = pNewList->pDummyTail;
    pNewList->pDummyTail->pPrev = pNewList->pDummyHead;

    pNewList->pDummyHead->pPrev = pNewList->pDummyTail->pNext = NULL;

    pNewList->size = 0;

    return pNewList;
}
Data *CreateData(const char *pNewName, const char *pNewPhone, const unsigned int pNewAge)
{
    Data *pNewData = (Data *)malloc(sizeof(Data));
    CHECK_MEMORY(pNewData);

    strcpy(pNewData->name, pNewName);
    strcpy(pNewData->phone, pNewPhone);
    pNewData->age = pNewAge;
    return pNewData;
}
Node *CreateNode(Data *pData, bool bNew, unsigned int offset)
{
    Node *pNewNode = (Node *)malloc(sizeof(Node));
    CHECK_MEMORY(pNewNode);

    pNewNode->bNew = true;

    pNewNode->Key = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(pNewNode->Key);

    strcpy(pNewNode->Key, pData->name);
    pNewNode->offset = offset;
    pNewNode->pCache = pData;
    pNewNode->bNew = bNew;

    pNewNode->pNext = NULL;
    pNewNode->pPrev = NULL;
    pNewNode->dataSize = sizeof(Data);
    return pNewNode;
}

char *GetKey(Node *pNode)
{
    return pNode->Key;
}
void InsertNodeToList(List *pList, Node *pNode)
{
    if (IsFullList(pList))
    {
        fprintf(stderr, "Error: LinkedList OverFlow.\n");
        exit(EXIT_FAILURE);
    }
    pNode->pPrev = pList->pDummyHead;
    pNode->pNext = pList->pDummyHead->pNext;

    pList->pDummyHead->pNext->pPrev = pNode;
    pList->pDummyHead->pNext = pNode;
    pList->size++;
}

Node *SearchDataFromList(List *pList, const char *KeyToSearch)
{
    Node *pNode = pList->pDummyHead->pNext;
    while (pNode != NULL && pNode != pList->pDummyTail)
    {
        if (strcmp(pNode->Key, KeyToSearch) == 0)
            return pNode;
        pNode = pNode->pNext;
    }

    return NULL;
}
Data *RemoveNodeFromList(List *pList, const char *KeyToRemove)
{
    if (IsEmptyList(pList))
    {
        return NULL;
    }
    Node *pNodeToRemove = SearchDataFromList(pList, KeyToRemove);
    void *pData = pNodeToRemove->pCache;

    pNodeToRemove->pPrev->pNext = pNodeToRemove->pNext;
    pNodeToRemove->pNext->pPrev = pNodeToRemove->pPrev;

    free(pNodeToRemove);
    pNodeToRemove = NULL;

    pList->size--;

    return pData;
}

void SortList(List *pList)
{
    QuickSortList(pList, pList->pDummyHead->pNext, pList->pDummyTail->pPrev);
}

void QuickSortList(List *pList, Node *pStart, Node *pEnd)
{
    if (IsLeftOrSame(pList, pEnd, pStart) || pStart == pList->pDummyTail || pEnd == pList->pDummyHead)
        return;

    Node *pNodePartition = PartitionList(pList, pStart, pEnd);
    QuickSortList(pList, pStart, pNodePartition->pPrev);
    QuickSortList(pList, pNodePartition->pNext, pEnd);
}

Node *PartitionList(List *pList, Node *pStart, Node *pEnd)
{
    Node *pPivot = pStart;
    pStart = pStart->pNext;
    while (IsLeftOrSame(pList, pStart, pEnd))
    {
        while (IsLeftOrSame(pList, pStart, pEnd) && ((Data *)(pPivot->pCache))->age >= ((Data *)(pStart->pCache))->age)
        {
            pStart = pStart->pNext;
            if (pStart == pList->pDummyTail->pPrev)
                break;
        }
        while (IsLeftOrSame(pList, pStart, pEnd) && ((Data *)(pPivot->pCache))->age < ((Data *)(pEnd->pCache))->age)
        {
            pEnd = pEnd->pPrev;
            if (pEnd == pList->pDummyHead->pNext)
                break;
        }
        if (IsLeftOrSame(pList, pStart, pEnd))
            SwapData(pStart, pEnd);
    }
    SwapData(pPivot, pEnd);
    return pEnd;
}
void SwapData(Node *pNode1, Node *pNode2)
{
    void *pTempCache = pNode1->pCache;
    pNode1->pCache = pNode2->pCache;
    pNode2->pCache = pTempCache;

    unsigned int tempOffset = pNode1->offset;
    pNode1->offset = pNode2->offset;
    pNode2->offset = tempOffset;

    char *pTempKey = (char *)malloc(sizeof(char) * LEN);

    strcpy(pTempKey, pNode1->Key);
    strcpy(pNode1->Key, pNode2->Key);
    strcpy(pNode2->Key, pTempKey);

    free(pTempKey);
    pTempKey = NULL;
}

bool IsLeftOrSame(List *pList, Node *pNode1, Node *pNode2)
{
    Node *pNodeCheck = pList->pDummyHead->pNext;
    while (pNodeCheck != NULL && pNodeCheck != pList->pDummyTail)
    {
        if (pNodeCheck == pNode1 || pNode1 == pNode2)
        {
            return true;
        }
        if (pNodeCheck == pNode2)
        {
            return false;
        }
        pNodeCheck = pNodeCheck->pNext;
    }
    return false;
}

void ChangeData(Node *pNode, const char *pPhoneToChange)
{
    Data *pData = pNode->pCache;
    strcpy(pData->phone, pPhoneToChange);
}

bool IsEmptyList(List *pList)
{
    return pList->size == 0;
}
bool IsFullList(List *pList)
{
    return pList->size == MAX_SPACE;
}

void PrintList(List *pList)
{
    if (pList == NULL || IsEmptyList(pList))
    {
        printf("\n" ANSI_YELLOW "[ Phonebook is empty ]" ANSI_RESET "\n\n");
        return;
    }

    printf("\n");
    printf(ANSI_BOLD "+------+----------------------------------+----------------------------------+---------+\n");
    printf("| %-4s | %-32s | %-32s | %-7s |\n", "NO", "NAME", "PHONE", "AGE");
    printf("+------+----------------------------------+----------------------------------+---------+" ANSI_RESET "\n");

    Node *pNode = pList->pDummyHead->pNext;
    size_t idx = 1;

    while (pNode != NULL && pNode != pList->pDummyTail)
    {

        Data *pData = (Data *)pNode->pCache;
        printf(ANSI_BOLD "| #%03zu " ANSI_RESET "|", idx++);
        PrintData(pData);
        pNode = pNode->pNext;
    }

    printf(ANSI_BOLD "+------+----------------------------------+----------------------------------+---------+\n");
    printf(" Total Records: %d / %d\n" ANSI_RESET "\n", pList->size, MAX_SPACE);
}

void PrintData(Data *pData)
{
    if (pData == NULL)
    {
        printf(ANSI_DIM " %-32s " ANSI_RESET "|" ANSI_DIM " %-32s " ANSI_RESET "|" ANSI_DIM " %-7s " ANSI_RESET "|\n",
               "(empty record)", "", "");
        return;
    }

    printf(ANSI_CYAN " %-32s" ANSI_RESET " |" ANSI_GREEN " %-32s" ANSI_RESET " |" ANSI_YELLOW " %3u yrs " ANSI_RESET "|\n",
           pData->name, pData->phone, pData->age);
}

void ReleaseList(List *pList)
{
    Node *pNode = pList->pDummyHead->pNext, *pCurr = pNode;
    while (pCurr != NULL && pCurr != pList->pDummyTail)
    {
        pCurr = pNode->pNext;
        free(pNode);
        pNode = pCurr;
    }
    free(pList);
    pList = NULL;
}
