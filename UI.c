#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <termios.h>
#include <unistd.h>

#include "UI.h"
#include "LinkedList.h"
#include "TerminalGuard.h"

#define UI_RESET "\033[0m"
#define UI_BOLD "\033[1m"
#define UI_CYAN "\033[36m"
#define UI_GREEN "\033[32m"
#define UI_YELLOW "\033[33m"
#define UI_RED "\033[31m"
#define UI_DIM "\033[2m"

void WaitForAnyKey(void)
{
    struct termios oldt, newt;

    fflush(stdout);
    if (tcgetattr(STDIN_FILENO, &oldt) != 0)
    {
        (void)getchar();
        return;
    }

    newt = oldt;
    newt.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    (void)getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
}

void ClearTerminalScreen(void)
{
    /* ANSI 이스케이프 시퀀스: 화면 지우기 + 커서를 (1,1)로 이동 */
    printf("\033[2J\033[H");
    fflush(stdout);
}

int ReadDigitImmediate(unsigned int *out_value)
{
    struct termios oldt, newt;
    char ch = 0;
    ssize_t n;

    if (out_value == NULL)
    {
        return -1;
    }

    if (tcgetattr(STDIN_FILENO, &oldt) != 0)
    {
        return -1;
    }

    newt = oldt;
    newt.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) != 0)
    {
        return -1;
    }

    n = read(STDIN_FILENO, &ch, 1);

    /* 원래 터미널 설정을 반드시 복구 */
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    if (n != 1 || ch < '0' || ch > '9')
    {
        return -1;
    }

    *out_value = ch - '0';
    return 0;
}
void PrintMenuBar(void)
{
    printf("\n");
    printf(UI_CYAN "┌──────────┬─────────┬────────────┬────────────┬──────────┬──────────┬───────────┐\n" UI_RESET);
    printf(UI_CYAN "│" UI_RESET " " UI_RED UI_BOLD "[0]" UI_RESET " EXIT " UI_CYAN "│" UI_RESET " " UI_GREEN UI_BOLD "[1]" UI_RESET " ADD " UI_CYAN "│" UI_RESET " " UI_YELLOW UI_BOLD "[2]" UI_RESET " REMOVE " UI_CYAN "│" UI_RESET " " UI_CYAN UI_BOLD "[3]" UI_RESET " SEARCH " UI_CYAN "│" UI_RESET " " UI_BOLD "[4]" UI_RESET " EDIT " UI_CYAN "│" UI_RESET " " UI_BOLD "[5]" UI_RESET " SORT " UI_CYAN "│" UI_RESET " " UI_BOLD "[6]" UI_RESET " PRINT " UI_CYAN "│\n" UI_RESET);
    printf(UI_CYAN "└──────────┴─────────┴────────────┴────────────┴──────────┴──────────┴───────────┘\n" UI_RESET);
    printf(UI_DIM "  db-cli" UI_RESET UI_BOLD " > " UI_RESET "Select option " UI_DIM "(hotkeys 0-6, no Enter): " UI_RESET);
    fflush(stdout);
}

int ReadMenuOptionImmediate()
{
    PrintMenuBar();
    MENU out_option = 0;
    char ch = 0;

    if (ReadKeyImmediateNoEcho(&ch) != 0)
    {
        return -1;
    }

    if (ch < '0' || ch > '6')
    {
        return -1;
    }

    printf(UI_GREEN "%c" UI_RESET "\n", ch);
    out_option = (MENU)(ch - '0');
    return out_option;
}
void InterFace(List *pList)
{
    PrintIntroBanner();
    MENU menuOption = 0;
    while (1)
    {
        RestoreTerminalMode();
        switch ((menuOption = ReadMenuOptionImmediate()))
        {
        case EXIT:
            UploadAllNewNodeToFile(pList);
            return;
        case ADD:
            AddUser(pList);
            break;
        case REMOVE:
            RemoveUser(pList);
            break;
        case SEARCH:
            SearchUser(pList);
            break;
        case EDIT:
            EditUser(pList);
            break;
        case SORT:
            SortUserByAge(pList);
            break;
        case PRINT:
            PrintUser(pList);
            break;
        default:
            printf("That's not the option.\n");
            break;
        }
        printf("Press any key to continue . . .");
        WaitForAnyKey();
        ClearTerminalScreen();
    }
}
void AddUser(List *pList)
{
    printf("Add User \n");
    char *newUserName = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(newUserName);
    char *newUserPhone = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(newUserPhone);
    unsigned int newUserAge;

    printf("Name: ");
    scanf("%s%*c", newUserName);
    printf("Phone: ");
    scanf("%s%*c", newUserPhone);
    printf("Age: ");
    scanf("%u%*c", &newUserAge);

    Data *newUserData = CreateData(newUserName, newUserPhone, newUserAge);
    Node *newUserNode = CreateNode(newUserData, true, 0);
    InsertNodeToList(pList, newUserNode);
    printf("%s was added.\n", newUserName);
    free(newUserName);
    newUserName = NULL;
    free(newUserPhone);
    newUserPhone = NULL;
}
void RemoveUser(List *pList)
{
    printf("Remove User \n");

    char *userNameToRemove = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(userNameToRemove);

    printf("Name: ");
    scanf("%s%*c", userNameToRemove);

    Node *pNodeToRemove = SearchDataFromList(pList, userNameToRemove);

    if (pNodeToRemove == NULL)
    {
        printf("%s is not in DATABASE.\n", userNameToRemove);
        return;
    }

    bool bNew = pNodeToRemove->bNew;
    if (bNew == false)
        RemoveDataFromFile(pNodeToRemove);

    Data *pDataToRemove = RemoveNodeFromList(pList, userNameToRemove);

    if (pDataToRemove == NULL)
    {
        printf("DATABASE is empty. Add some Data.\n");
        return;
    }

    printf("%s was removed.\n", userNameToRemove);
    free(userNameToRemove);
    userNameToRemove = NULL;
}
void SearchUser(List *pList)
{
    printf("Search User\n");
    char *userNameToSearch = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(userNameToSearch);

    printf("Name: ");
    scanf("%s%*c", userNameToSearch);
    Node *dataToSearch = SearchDataFromList(pList, userNameToSearch);

    if (dataToSearch != NULL)
    {
        Data *pData = dataToSearch->pCache;
        PrintData(pData);
    }
    else
    {
        printf("%s is not in DATABASE.\n", userNameToSearch);
    }

    free(userNameToSearch);
    userNameToSearch = NULL;
}
void EditUser(List *pList)
{
    printf("Edit User \n");
    char *userNameToEdit = (char *)malloc(sizeof(char) * LEN);
    CHECK_MEMORY(userNameToEdit);

    printf("Name: ");
    scanf("%s%*c", userNameToEdit);
    Node *dataToEdit = SearchDataFromList(pList, userNameToEdit);

    if (dataToEdit == NULL)
    {
        printf("%s is not in DATABASE.\n", userNameToEdit);
        return;
    }

    char *userPhoneToEdit = (char *)malloc(sizeof(char) * LEN);

    printf("Enter phone to Edit: ");
    scanf("%s%*c", userPhoneToEdit);
    ChangeData(dataToEdit, userPhoneToEdit);
    EditUserToFile(dataToEdit);

    printf("Edit\n");
    PrintData(dataToEdit->pCache);

    free(userPhoneToEdit);
    free(userNameToEdit);
    userPhoneToEdit = NULL;
    userNameToEdit = NULL;
}
void SortUserByAge(List *pList)
{
    if (IsEmptyList(pList))
    {
        printf("DATABASE is empty. Add some Data.\n");
        return;
    }
    printf("Sort users by there age\n ");
    SortList(pList);
}
void PrintUser(List *pList)
{
    if (IsEmptyList(pList))
    {
        printf("DATABASE is empty. Add some Data.\n");
        return;
    }
    printf("DATABASE\n");
    PrintList(pList);
}

void PrintIntroBanner(void)
{
    printf(
        "/******************************************************************************\n"
        " *                                                                            *\n"
        " *                    PHONEBOOK DATABASE MANAGEMENT SYSTEM                    *\n"
        " *              Thank You for Using Our DATABASE System. (v1.0)               *\n"
        " *                                                                            *\n"
        " *   - In-memory & persistent record storage for contact entries              *\n"
        " *   - Supports insertion of Name, Phone Number, and Age attributes           *\n"
        " *   - Provides age-based sorting across indexed records                      *\n"
        " *                                                                            *\n"
        " *   Make your own phonebook DB, add entries, sort by age, and enjoy!         *\n"
        " *   Thank you again for running this build.                                  *\n"
        " *                                  . . .                                     *\n"
        " *                                                                            *\n"
        " *   Author  : Woojin Choi                                                    *\n"
        " *   Created : 2026-12-19                                                     *\n"
        " *                                                                            *\n"
        " ******************************************************************************\n"
        " *   Press any key to start the program . . .                                 *\n"
        " ******************************************************************************/\n");

    WaitForAnyKey();
    ClearTerminalScreen();
}