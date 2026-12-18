/*
 * menu.h
 * Public interface of the Main Dashboard (pillar selection menu).
 */
#ifndef MENU_H
#define MENU_H

/*
 * Shows the main dashboard and handles the user's choices in a loop.
 * Returns 1 when the user chooses Logout (go back to the login screen).
 * Returns 0 if the input stream ended and the program should exit.
 */
int main_dashboard(const char *logged_in_id);

#endif /* MENU_H */
