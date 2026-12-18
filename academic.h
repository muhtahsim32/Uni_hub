/*
 * academic.h
 * Public interface of the Academic Pillar.
 */
#ifndef ACADEMIC_H
#define ACADEMIC_H

/* Runs the Academic Pillar menu. The logged-in User ID (Mentor Connect) comes from
 * login_current_user() in login.h. Returns 1 when the user goes back. */
int academic_menu(void);

/* Optional helper functions for startup and dashboard summaries. */
void academic_init(void);
void academic_show_summary(void);

#endif /* ACADEMIC_H */
