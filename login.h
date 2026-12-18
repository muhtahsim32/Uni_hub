/*
 * login.h
 * Public interface of the Login module.
 * Keeps the demo credentials and the login screen logic.
 */
#ifndef LOGIN_H
#define LOGIN_H

#include <stddef.h>

/*
 * Shows the login screen and keeps asking until the credentials are correct.
 * On success, copies the logged-in User ID into logged_in_id and returns 1.
 * Returns 0 if the input stream ended (for example Ctrl+D), so the
 * program can exit cleanly instead of looping forever.
 */
int login_screen(char *logged_in_id, size_t size);

/*
 * Returns the User ID of the student who is logged in right now
 * ("Unknown" if nobody is). Pillars that keep the old menu signatures
 * (emergency_menu(void), academic_menu(void)) use this to know the user.
 */
const char *login_current_user(void);

#endif /* LOGIN_H */
