/*
 * emergency.h
 * Public interface of the Emergency Pillar.
 */
#ifndef EMERGENCY_H
#define EMERGENCY_H

#define DONOR_NAME_SIZE    64
#define DONOR_GROUP_SIZE   4     /* "AB+" + '\0' */
#define DONOR_CONTACT_SIZE 16
#define DONOR_DEPT_SIZE    64

/* One blood donor record. All fields are strings so phone numbers keep
 * their leading zeros. */
typedef struct {
    char name[DONOR_NAME_SIZE];
    char blood_group[DONOR_GROUP_SIZE];
    char contact[DONOR_CONTACT_SIZE];
    char department[DONOR_DEPT_SIZE];
} BloodDonor;

/*
 * Opens the Emergency Pillar menu and runs it until the user chooses
 * "Back to Main Dashboard". The logged-in User ID (author / requester in
 * Project Collaboration) comes from login_current_user() in login.h.
 * Returns 1 for a normal return, 0 if the input stream ended.
 */
int emergency_menu(void);

#endif /* EMERGENCY_H */
