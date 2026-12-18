/*
 * community.h
 * Public interface of the Community Pillar (Manage Meetups, Buy and Sell).
 */
#ifndef COMMUNITY_H
#define COMMUNITY_H

/* Main menu of the Community Pillar. The logged-in User ID comes from
 * login_current_user() in login.h.
 * Returns 1 normally (back to the dashboard), 0 if input ended. */
int community_menu(void);

#endif /* COMMUNITY_H */