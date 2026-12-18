/*
 * login.c
 * Terminal login system.
 *
 * NOTE: The credentials below are hardcoded for DEMONSTRATION PURPOSES ONLY.
 * A real system must never store plain-text passwords in source code.
 */
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <conio.h>     /* _getch: read a key without showing it (Windows) */
#include <io.h>        /* _isatty */
#else
#include <termios.h>   /* turn off echo while typing the password (Linux) */
#include <unistd.h>    /* isatty, STDIN_FILENO */
#endif
#include "login.h"

#define INPUT_SIZE 64

/* One authorized account. */
typedef struct {
    const char *user_id;
    const char *password;
} Account;

/* The only three accounts allowed to log in (demo only). */
static const Account accounts[] = {
    { "253-35-503", "503h1" },
    { "253-35-183", "183h1" },
    { "253-35-130", "130h1" }
};
static const int account_count = sizeof(accounts) / sizeof(accounts[0]);

/* The User ID of the student who is logged in now. */
static char current_user[INPUT_SIZE] = "Unknown";

const char *login_current_user(void)
{
    return current_user;
}

/*
 * Reads one line using fgets(), removes the trailing newline and throws away
 * any extra characters that did not fit in the buffer.
 * Returns 1 on success, 0 on end of input.
 */
static int read_line(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard the rest of the long line */
        }
    }
    return 1;
}

/*
 * Reads a password without showing the typed characters.
 * If the input is not a real terminal (e.g. piped test input), it simply
 * reads normally. Works on Windows and Linux.
 */
#ifdef _WIN32
static int read_password(char *buffer, size_t size)
{
    size_t length = 0;
    int ch;

    if (!_isatty(0)) {
        return read_line(buffer, size);
    }
    while (1) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') {
            break;
        }
        if (ch == 3 || ch == 26) {          /* Ctrl+C or Ctrl+Z */
            printf("\n");
            return 0;
        }
        if (ch == 0 || ch == 224) {         /* arrow / function key */
            (void)_getch();
            continue;
        }
        if (ch == 8) {                      /* Backspace */
            if (length > 0) {
                length--;
            }
            continue;
        }
        if (length + 1 < size) {
            buffer[length++] = (char)ch;
        }
    }
    buffer[length] = '\0';
    printf("\n");
    return 1;
}
#else
static int read_password(char *buffer, size_t size)
{
    struct termios old_settings, new_settings;
    int hide = isatty(STDIN_FILENO);
    int ok;

    if (hide) {
        tcgetattr(STDIN_FILENO, &old_settings);
        new_settings = old_settings;
        new_settings.c_lflag &= ~(tcflag_t)ECHO;   /* switch echo off */
        tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
    }

    ok = read_line(buffer, size);

    if (hide) {
        tcsetattr(STDIN_FILENO, TCSANOW, &old_settings); /* restore echo */
        printf("\n");
    }
    return ok;
}
#endif

/* Returns 1 if both the User ID and the password match one account. */
static int check_credentials(const char *user_id, const char *password)
{
    for (int i = 0; i < account_count; i++) {
        if (strcmp(user_id, accounts[i].user_id) == 0 &&
            strcmp(password, accounts[i].password) == 0) {
            return 1;
        }
    }
    return 0;
}

int login_screen(char *logged_in_id, size_t size)
{
    char user_id[INPUT_SIZE];
    char password[INPUT_SIZE];

    while (1) {
        printf("\n====================================\n");
        printf("       UNIVERSITY EXPERT HUB\n");
        printf("====================================\n");
        printf("              LOGIN\n");
        printf("====================================\n\n");

        printf("Enter User ID: ");
        fflush(stdout);
        if (!read_line(user_id, sizeof(user_id))) {
            return 0;
        }

        printf("Enter Password: ");
        fflush(stdout);
        if (!read_password(password, sizeof(password))) {
            return 0;
        }

        if (check_credentials(user_id, password)) {
            snprintf(logged_in_id, size, "%s", user_id);
            snprintf(current_user, sizeof(current_user), "%s", user_id);
            printf("\nLogin successful! Welcome, %s.\n", user_id);
            return 1;
        }

        printf("\nInvalid User ID or Password. Please try again.\n");
    }
}
