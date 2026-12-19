#pragma once

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios *TerminalGuardState(void)
{
    static struct termios orig;
    return &orig;
}

static int *TerminalGuardSavedFlag(void)
{
    static int saved = 0;
    return &saved;
}

static inline void RestoreTerminalMode(void)
{
    int *saved = TerminalGuardSavedFlag();
    if (!(*saved) || !isatty(STDIN_FILENO))
    {
        return;
    }

    struct termios restored = *TerminalGuardState();
    restored.c_lflag |= (tcflag_t)(ICANON | ECHO);

    int rc;
    do
    {
        rc = tcsetattr(STDIN_FILENO, TCSANOW, &restored);
    } while (rc != 0 && errno == EINTR);
}

static inline void HandleSignalAndRestore(int sig)
{
    RestoreTerminalMode();
    _exit(128 + sig);
}

static inline void InitTerminalGuard(void)
{
    int *saved = TerminalGuardSavedFlag();
    if (*saved || !isatty(STDIN_FILENO))
    {
        return;
    }

    struct termios *orig = TerminalGuardState();
    if (tcgetattr(STDIN_FILENO, orig) == 0)
    {
        orig->c_lflag |= (tcflag_t)(ICANON | ECHO);
        *saved = 1;
        atexit(RestoreTerminalMode);
        signal(SIGINT, HandleSignalAndRestore);
        signal(SIGTERM, HandleSignalAndRestore);
    }
}

static inline int ReadKeyImmediateNoEcho(char *out_ch)
{
    if (out_ch == NULL)
    {
        return -1;
    }

    InitTerminalGuard();
    if (!(*TerminalGuardSavedFlag()))
    {
        int c = getchar();
        if (c == EOF)
        {
            return -1;
        }
        *out_ch = (char)c;
        return 0;
    }

    struct termios raw = *TerminalGuardState();
    raw.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    int rc;
    do
    {
        rc = tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    } while (rc != 0 && errno == EINTR);

    if (rc != 0)
    {
        return -1;
    }

    char ch = 0;
    ssize_t n;
    do
    {
        n = read(STDIN_FILENO, &ch, 1);
    } while (n < 0 && errno == EINTR);

    RestoreTerminalMode();

    if (n != 1)
    {
        return -1;
    }

    *out_ch = ch;
    return 0;
}