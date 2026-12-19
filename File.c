#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "File.h"
#include "LinkedList.h"

void UploadAllNewNodeToFile(List *pList)
{
    FILE *fp = NULL;
    fp = fopen("DATABASE.dat", "ab+");
    if (fp == NULL)
        return;

    Node *pNode = pList->pDummyHead->pNext;
    while (pNode != NULL && pNode != pList->pDummyTail)
    {
        if (pNode->bNew == true)
        {
            fwrite(pNode->pCache, pNode->dataSize, 1, fp);
            pNode->bNew = false;
        }

        pNode = pNode->pNext;
    }

    fclose(fp);
    return;
}
void GetAllNodeFromFileToList(List *pList)
{
    FILE *fp = NULL;
    fp = fopen("DATABASE.dat", "rb");
    if (fp == NULL)
        return;

    Node *pUserNode = (Node *)malloc(sizeof(Node));
    CHECK_MEMORY(pUserNode);
    int offset = 0;

    while (1)
    {
        Data *pUser = (Data *)malloc(sizeof(Data));
        size_t size = fread(pUser, sizeof(Data), 1, fp);

        if (size == 0)
            break;
        ++offset;

        if (*(pUser->name) == '\0')
            continue;
        pUserNode = CreateNode(pUser, false, offset - 1);
        InsertNodeToList(pList, pUserNode);
        pUserNode = NULL;
    }
    fclose(fp);
    return;
}
void RemoveDataFromFile(Node *pNodeToRemove)
{
    if (pNodeToRemove == NULL || pNodeToRemove->bNew == true)
        return;

    FILE *fp = fopen("DATABASE.dat", "r+b");

    Data emptyData = {0};
    fseek(fp, (pNodeToRemove->offset * sizeof(Data)), SEEK_SET);
    fwrite(&emptyData, sizeof(Data), 1, fp);

    fclose(fp);
    return;
}
void EditUserToFile(Node *pNodeToEdit)
{
    if (pNodeToEdit == NULL || pNodeToEdit->bNew == true)
        return;

    FILE *fp = fopen("DATABASE.dat", "r+b");

    Data *dataToEdit = pNodeToEdit->pCache;
    fseek(fp, (pNodeToEdit->offset * sizeof(Data)), SEEK_SET);
    fwrite(dataToEdit, sizeof(Data), 1, fp);

    fclose(fp);
    return;
}