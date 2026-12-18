/*
 * main.c
 * The ONLY file that contains main(). It is the central integration point:
 * login first, then the main dashboard, repeated until the program ends.
 */
#include <stdio.h>
#include "login.h"
#include "menu.h"

int main(void)
{
    char user_id[64];

    /* login_screen() returns 0 only when the input stream ends. */
    while (login_screen(user_id, sizeof(user_id))) {
        /* main_dashboard() returns 1 on Logout (back to login), 0 on EOF. */
        if (!main_dashboard(user_id)) {
            break;
        }
    }

    printf("\nGoodbye!\n");
    return 0;
}
