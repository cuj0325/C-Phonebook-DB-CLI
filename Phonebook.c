#include "LinkedList.h"
#include "UI.h"
#include "TerminalGuard.h"
#include "File.h"

int main(void)
{
    InitTerminalGuard();

    List *pTestList = CreateLinkedList();
    GetAllNodeFromFileToList(pTestList);

    InterFace(pTestList);
    ReleaseList(pTestList);

    return 0;
}