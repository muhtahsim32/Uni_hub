/*
 * menu.c
 * Main Dashboard: lets the user choose one of the four pillars or log out.
 *
 * INTEGRATION NOTE:
 * Only the Emergency Pillar is implemented now, so options 1, 2 and 4 print
 * "under development". When a teammate's pillar is ready:
 *   1. add  #include "academic.h"  (or expert_hub.h / community.h) below,
 *   2. replace the printf in the matching case with the pillar's menu call,
 *   3. add the teammate's .c file to the gcc command.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "menu.h"
#include "emergency.h"
#include "academic.h"
#include "expert_hub.h"
#include "community.h"

#define INPUT_SIZE 64

/* Reads one line with fgets() and removes the newline. Returns 0 on EOF. */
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
        }
    }
    return 1;
}

/*
 * Reads a menu number. Returns the number, -1 if the text is not a valid
 * whole number, or -2 if the input ended.
 */
static int read_choice(void)
{
    char line[INPUT_SIZE];
    char *end;

    if (!read_line(line, sizeof(line))) {
        return -2;
    }
    long value = strtol(line, &end, 10);
    if (end == line || *end != '\0') {
        return -1;
    }
    return (int)value;
}

static void print_dashboard(void)
{
    printf("\n====================================\n");
    printf("          MAIN DASHBOARD\n");
    printf("====================================\n\n");
    printf("1. Academic Pillar\n");
    printf("2. Expert Hub Pillar\n");
    printf("3. Emergency Pillar\n");
    printf("4. Community Pillar\n");
    printf("5. Logout\n\n");
    printf("Enter your choice: ");
    fflush(stdout);
}

int main_dashboard(const char *logged_in_id)
{
    while (1) {
        print_dashboard();
        int choice = read_choice();

        switch (choice) {
        case -2:
            return 0;                       /* input ended */
        case 1:
            if (!academic_menu()) {
                return 0;
            }
            break;
        case 2:
            if (!expert_hub_menu(logged_in_id)) {
                return 0;
            }
            break;
        case 3:
            if (!emergency_menu()) {
                return 0;                   /* input ended inside pillar */
            }
            break;
        case 4:
            if (!community_menu()) {
                return 0;
            }
            break;
        case 5:
            printf("\nLogged out successfully.\n");
            return 1;
        default:
            printf("\nInvalid choice. Please enter a number from 1 to 5.\n");
            break;
        }
    }
}
