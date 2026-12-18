/*
 * emergency.c
 * Emergency Pillar: campus ambulance request, E-cart request, blood donors.
 * This is a DEMONSTRATION system: no real ambulance or vehicle is contacted.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "emergency.h"
#include "login.h"

#define INPUT_SIZE    64
#define LOCATION_SIZE 100
#define CONTACT_SIZE  32

/* ------------------------------------------------------------------ */
/* Donor data. Add new donors by adding a line and the macro updates   */
/* the count automatically.                                            */
/* ------------------------------------------------------------------ */
static const BloodDonor donors[] = {
    { "Md. Muhtahsim Islam Mukim", "B+", "01864963193", "Not Provided" },
    { "Toriqul Islam",             "B+", "01318920597", "Not Provided" },
    { "Raiyan Reza",               "A+", "01927339573", "Not Provided" }
};
#define DONOR_COUNT ((int)(sizeof(donors) / sizeof(donors[0])))

/* The eight supported blood groups. */
static const char *blood_groups[] = {
    "A+", "B+", "A-", "B-", "AB+", "AB-", "O+", "O-"
};
#define BLOOD_GROUP_COUNT ((int)(sizeof(blood_groups) / sizeof(blood_groups[0])))

/* ------------------------------------------------------------------ */
/* Input helpers                                                       */
/* ------------------------------------------------------------------ */

/* Reads one line with fgets(), removes the newline. Returns 0 on EOF. */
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

/* Reads a menu number: number, -1 = invalid text, -2 = input ended. */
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

/* Removes spaces at the start and end of a string (in place). */
static void trim(char *text)
{
    size_t len = strlen(text);
    size_t start = 0;

    while (len > 0 && isspace((unsigned char)text[len - 1])) {
        text[--len] = '\0';
    }
    while (text[start] != '\0' && isspace((unsigned char)text[start])) {
        start++;
    }
    if (start > 0) {
        memmove(text, text + start, strlen(text + start) + 1);
    }
}

/*
 * Checks a phone number string.
 * Valid: optional leading '+', then 10 to 15 digits only.
 * The number stays a string, so leading zeros are never lost.
 */
static int is_valid_contact(const char *number)
{
    size_t i = 0;
    size_t digits = 0;

    if (number[0] == '+') {
        i = 1;
    }
    for (; number[i] != '\0'; i++) {
        if (!isdigit((unsigned char)number[i])) {
            return 0;
        }
        digits++;
    }
    return digits >= 10 && digits <= 15;
}

/*
 * Asks for location and contact number, repeating until both are valid.
 * Returns 1 on success, 0 if the input ended.
 */
static int ask_location_and_contact(char *location, size_t loc_size,
                                    char *contact, size_t con_size)
{
    while (1) {
        printf("Enter your current location: ");
        fflush(stdout);
        if (!read_line(location, loc_size)) {
            return 0;
        }
        trim(location);
        if (location[0] != '\0') {
            break;
        }
        printf("Location cannot be empty. Please try again.\n");
    }

    while (1) {
        printf("Enter your contact number: ");
        fflush(stdout);
        if (!read_line(contact, con_size)) {
            return 0;
        }
        trim(contact);
        if (is_valid_contact(contact)) {
            break;
        }
        printf("Invalid contact number. Use 10 to 15 digits only "
               "(example: 01712345678).\n");
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* Feature 1: Campus ambulance                                         */
/* ------------------------------------------------------------------ */
static int dispatch_ambulance(void)
{
    char location[LOCATION_SIZE];
    char contact[CONTACT_SIZE];

    printf("\n====================================\n");
    printf("       CAMPUS AMBULANCE SERVICE\n");
    printf("====================================\n\n");

    if (!ask_location_and_contact(location, sizeof(location),
                                  contact, sizeof(contact))) {
        return 0;
    }

    printf("\nAmbulance Request Submitted Successfully!\n\n");
    printf("Your Location: %s\n", location);
    printf("Contact Number: %s\n\n", contact);
    printf("Please wait for campus emergency assistance.\n");
    printf("(Demo system: no real ambulance has been dispatched.)\n");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Feature 2: E-cart transport                                         */
/* ------------------------------------------------------------------ */
static int request_ecart(void)
{
    char location[LOCATION_SIZE];
    char contact[CONTACT_SIZE];

    printf("\n====================================\n");
    printf("          E-CART TRANSPORT\n");
    printf("====================================\n\n");

    if (!ask_location_and_contact(location, sizeof(location),
                                  contact, sizeof(contact))) {
        return 0;
    }

    printf("\nE-cart Request Submitted Successfully!\n\n");
    printf("Your Location: %s\n", location);
    printf("Contact Number: %s\n\n", contact);
    printf("Thank you for using our campus transport service.\n");
    printf("(Demo system: this is not a real transport booking.)\n");
    return 1;
}

/* ------------------------------------------------------------------ */
/* Feature 3: Blood service                                            */
/* ------------------------------------------------------------------ */

/* Converts text to upper case in place, so "ab+" becomes "AB+". */
static void to_upper_case(char *text)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

/* Returns 1 if the text is one of the eight supported blood groups. */
static int is_valid_blood_group(const char *group)
{
    for (int i = 0; i < BLOOD_GROUP_COUNT; i++) {
        if (strcmp(group, blood_groups[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Prints every donor whose blood group matches. Shows a message if none. */
static void show_donors(const char *group)
{
    int found = 0;

    for (int i = 0; i < DONOR_COUNT; i++) {
        if (strcmp(donors[i].blood_group, group) == 0) {
            if (found == 0) {
                printf("\n====================================\n");
                printf("          BLOOD DONOR LIST\n");
                printf("====================================\n");
            } else {
                printf("\n------------------------------------\n");
            }
            printf("\nName: %s\n", donors[i].name);
            printf("Blood Group: %s\n", donors[i].blood_group);
            printf("Contact: %s\n", donors[i].contact);
            printf("Department: %s\n", donors[i].department);
            found++;
        }
    }

    if (found == 0) {
        printf("\nNo donor found for this blood group.\n");
    } else {
        printf("\n====================================\n");
    }
}

static int access_blood_service(void)
{
    char input[INPUT_SIZE];

    while (1) {
        printf("\n====================================\n");
        printf("          BLOOD DONOR SERVICE\n");
        printf("====================================\n\n");
        printf("Available Blood Groups:\n\n");
        for (int i = 0; i < BLOOD_GROUP_COUNT; i++) {
            printf("%s\n", blood_groups[i]);
        }
        printf("\n");

        /* Ask until a valid group is typed (or 0 to go back). */
        while (1) {
            printf("Enter your required blood group (or 0 to go back): ");
            fflush(stdout);
            if (!read_line(input, sizeof(input))) {
                return 0;
            }
            trim(input);
            to_upper_case(input);

            if (strcmp(input, "0") == 0) {
                return 1;
            }
            if (is_valid_blood_group(input)) {
                break;
            }
            printf("Please input correct blood group.\n");
        }

        show_donors(input);

        /* Option to search again or return to the Emergency menu. */
        while (1) {
            printf("\n1. Search another blood group\n");
            printf("2. Back to Emergency Pillar menu\n\n");
            printf("Enter your choice: ");
            fflush(stdout);
            int choice = read_choice();
            if (choice == -2) {
                return 0;
            }
            if (choice == 1) {
                break;              /* outer loop shows the list again */
            }
            if (choice == 2) {
                return 1;
            }
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }
}

/* ------------------------------------------------------------------ */
/* Feature 4: Student Project Collaboration                            */
/* Flow: post a project -> others send a join request ->               */
/*       the post author approves or rejects the request.              */
/* Demo data only: everything is kept in memory while the program runs.*/
/* ------------------------------------------------------------------ */
#define MAX_PROJECTS      30
#define MAX_JOIN_REQUESTS 100
#define ID_SIZE           32
#define TITLE_SIZE        64
#define DESC_SIZE         160
#define SKILL_SIZE        80
#define MSG_SIZE          120

#define REQ_PENDING  0
#define REQ_APPROVED 1
#define REQ_REJECTED 2

typedef struct {
    char author[ID_SIZE];          /* User ID of the post author        */
    char title[TITLE_SIZE];
    char description[DESC_SIZE];
    char skills[SKILL_SIZE];       /* skills the team is looking for    */
    int  max_members;              /* team size, author included        */
    int  members;                  /* current size, author included     */
} Project;

typedef struct {
    int  project;                  /* index in projects[]               */
    char requester[ID_SIZE];       /* User ID of the student asking     */
    char message[MSG_SIZE];
    int  status;                   /* REQ_PENDING / APPROVED / REJECTED */
} JoinRequest;

static Project     projects[MAX_PROJECTS];
static int         project_count = 0;
static JoinRequest join_requests[MAX_JOIN_REQUESTS];
static int         join_count = 0;

/* Safe string copy: always terminates, never overflows. */
static void copy_str(char *dst, size_t size, const char *src)
{
    snprintf(dst, size, "%s", src);
}

/* Asks until a non-empty text is typed. Returns 0 if the input ended. */
static int ask_text(const char *prompt, char *buffer, size_t size)
{
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (!read_line(buffer, size)) {
            return 0;
        }
        trim(buffer);
        if (buffer[0] != '\0') {
            return 1;
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

/* Asks until a number from min to max is typed. Returns -2 if input ended. */
static int ask_number(const char *prompt, int min, int max)
{
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        int value = read_choice();
        if (value == -2) {
            return -2;
        }
        if (value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Please enter a number from %d to %d.\n",
               min, max);
    }
}

static const char *status_text(int status)
{
    if (status == REQ_APPROVED) return "Approved";
    if (status == REQ_REJECTED) return "Rejected";
    return "Pending";
}

/* Adds a few sample posts the first time the feature is opened, so the
 * whole flow can be tested with the demo accounts. */
static void collab_load_samples(void)
{
    static int loaded = 0;

    if (loaded) {
        return;
    }
    loaded = 1;

    copy_str(projects[0].author, ID_SIZE, "253-35-503");
    copy_str(projects[0].title, TITLE_SIZE, "Campus Safety Alert App");
    copy_str(projects[0].description, DESC_SIZE,
             "Terminal app that sends quick safety alerts to students.");
    copy_str(projects[0].skills, SKILL_SIZE, "C programming, UI design");
    projects[0].max_members = 4;
    projects[0].members = 1;

    copy_str(projects[1].author, ID_SIZE, "253-35-082");
    copy_str(projects[1].title, TITLE_SIZE, "Smart Attendance System");
    copy_str(projects[1].description, DESC_SIZE,
             "Record class attendance and show simple reports.");
    copy_str(projects[1].skills, SKILL_SIZE, "Databases, file handling");
    projects[1].max_members = 3;
    projects[1].members = 1;
    project_count = 2;

    /* One pending request so the author (253-35-503) can test Approve. */
    join_requests[0].project = 0;
    copy_str(join_requests[0].requester, ID_SIZE, "253-35-130");
    copy_str(join_requests[0].message, MSG_SIZE, "I can help with UI design.");
    join_requests[0].status = REQ_PENDING;
    join_count = 1;
}

/* Number of pending requests waiting for this author's decision. */
static int count_pending_for(const char *user)
{
    int count = 0;

    for (int i = 0; i < join_count; i++) {
        if (join_requests[i].status == REQ_PENDING &&
            strcmp(projects[join_requests[i].project].author, user) == 0) {
            count++;
        }
    }
    return count;
}

static void list_projects(const char *user)
{
    if (project_count == 0) {
        printf("\nNo projects have been posted yet.\n");
        return;
    }

    printf("\n====================================\n");
    printf("        OPEN PROJECT POSTS\n");
    printf("====================================\n");
    for (int i = 0; i < project_count; i++) {
        const Project *p = &projects[i];
        printf("\n%d. %s%s\n", i + 1, p->title,
               strcmp(p->author, user) == 0 ? "  (your post)" : "");
        printf("   Author : %s\n", p->author);
        printf("   About  : %s\n", p->description);
        printf("   Needs  : %s\n", p->skills);
        printf("   Team   : %d / %d members%s\n", p->members, p->max_members,
               p->members >= p->max_members ? "  [FULL]" : "");
    }
}

/* Returns 1 normally, 0 if the input ended. */
static int post_project(const char *user)
{
    Project *p;
    int size;

    if (project_count >= MAX_PROJECTS) {
        printf("\nError: project storage is full (maximum %d).\n",
               MAX_PROJECTS);
        return 1;
    }

    printf("\n====================================\n");
    printf("         POST A NEW PROJECT\n");
    printf("====================================\n\n");

    p = &projects[project_count];
    if (!ask_text("Project title: ", p->title, sizeof(p->title))) return 0;
    if (!ask_text("Short description: ", p->description,
                  sizeof(p->description))) return 0;
    if (!ask_text("Skills you need (example: C, design): ", p->skills,
                  sizeof(p->skills))) return 0;
    size = ask_number("Team size including you (2-10): ", 2, 10);
    if (size == -2) return 0;

    copy_str(p->author, sizeof(p->author), user);
    p->max_members = size;
    p->members = 1;
    project_count++;

    printf("\nProject posted successfully!\n");
    printf("Students can now send join requests. You will approve or "
           "reject them\nfrom \"Review Join Requests\".\n");
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int request_join(const char *user)
{
    int choice, index;
    char message[MSG_SIZE];

    if (project_count == 0) {
        printf("\nNo projects have been posted yet.\n");
        return 1;
    }

    list_projects(user);
    choice = ask_number("\nEnter project number to join (0 to cancel): ",
                        0, project_count);
    if (choice == -2) return 0;
    if (choice == 0) {
        printf("Request cancelled.\n");
        return 1;
    }
    index = choice - 1;

    if (strcmp(projects[index].author, user) == 0) {
        printf("\nYou cannot join your own project.\n");
        return 1;
    }
    if (projects[index].members >= projects[index].max_members) {
        printf("\nSorry, this project team is already full.\n");
        return 1;
    }
    for (int i = 0; i < join_count; i++) {
        if (join_requests[i].project == index &&
            strcmp(join_requests[i].requester, user) == 0) {
            if (join_requests[i].status == REQ_PENDING) {
                printf("\nYou already have a pending request for this "
                       "project.\n");
                return 1;
            }
            if (join_requests[i].status == REQ_APPROVED) {
                printf("\nYou are already a member of this project.\n");
                return 1;
            }
            /* A rejected request may be sent again. */
        }
    }
    if (join_count >= MAX_JOIN_REQUESTS) {
        printf("\nError: join request storage is full.\n");
        return 1;
    }

    if (!ask_text("Short message to the author: ", message,
                  sizeof(message))) return 0;

    join_requests[join_count].project = index;
    copy_str(join_requests[join_count].requester, ID_SIZE, user);
    copy_str(join_requests[join_count].message, MSG_SIZE, message);
    join_requests[join_count].status = REQ_PENDING;
    join_count++;

    printf("\nJoin request sent to the post author (%s).\n",
           projects[index].author);
    printf("Status: Pending. Check \"My Join Requests\" for the decision.\n");
    return 1;
}

/* Post author reviews requests made to his or her own projects.
 * Returns 1 normally, 0 if the input ended. */
static int review_requests(const char *user)
{
    int shown = 0;
    int choice, action;
    JoinRequest *req;

    printf("\n====================================\n");
    printf("      JOIN REQUESTS ON MY POSTS\n");
    printf("====================================\n");

    for (int i = 0; i < join_count; i++) {
        const Project *p = &projects[join_requests[i].project];
        if (strcmp(p->author, user) != 0) {
            continue;
        }
        printf("\nRequest %d  [%s]\n", i + 1,
               status_text(join_requests[i].status));
        printf("   Project : %s (%d/%d members)\n", p->title, p->members,
               p->max_members);
        printf("   From    : %s\n", join_requests[i].requester);
        printf("   Message : %s\n", join_requests[i].message);
        shown++;
    }

    if (shown == 0) {
        printf("\nNo one has requested to join your projects yet.\n");
        return 1;
    }

    choice = ask_number("\nEnter request number to review (0 to go back): ",
                        0, join_count);
    if (choice == -2) return 0;
    if (choice == 0) return 1;

    req = &join_requests[choice - 1];
    if (strcmp(projects[req->project].author, user) != 0) {
        printf("\nThat request is not for one of your projects.\n");
        return 1;
    }
    if (req->status != REQ_PENDING) {
        printf("\nThis request was already %s.\n",
               req->status == REQ_APPROVED ? "approved" : "rejected");
        return 1;
    }

    printf("\n1. Approve\n2. Reject\n0. Cancel\n\n");
    action = ask_number("Enter your choice: ", 0, 2);
    if (action == -2) return 0;

    if (action == 1) {
        Project *p = &projects[req->project];
        if (p->members >= p->max_members) {
            printf("\nYour team is already full. Cannot approve.\n");
            return 1;
        }
        p->members++;
        req->status = REQ_APPROVED;
        printf("\nApproved! %s has joined \"%s\" (%d/%d members).\n",
               req->requester, p->title, p->members, p->max_members);
    } else if (action == 2) {
        req->status = REQ_REJECTED;
        printf("\nRequest from %s was rejected.\n", req->requester);
    } else {
        printf("\nNo change made.\n");
    }
    return 1;
}

static void show_my_requests(const char *user)
{
    int shown = 0;

    printf("\n====================================\n");
    printf("         MY JOIN REQUESTS\n");
    printf("====================================\n");

    for (int i = 0; i < join_count; i++) {
        if (strcmp(join_requests[i].requester, user) != 0) {
            continue;
        }
        printf("\nProject : %s\n", projects[join_requests[i].project].title);
        printf("Author  : %s\n", projects[join_requests[i].project].author);
        printf("Status  : %s\n", status_text(join_requests[i].status));
        shown++;
    }
    if (shown == 0) {
        printf("\nYou have not sent any join requests yet.\n");
    }
}

/* Returns 1 for "back", 0 if the input ended. */
static int project_collaboration(const char *user)
{
    collab_load_samples();

    while (1) {
        int pending = count_pending_for(user);
        int choice;

        printf("\n====================================\n");
        printf("   STUDENT PROJECT COLLABORATION\n");
        printf("====================================\n\n");
        if (pending > 0) {
            printf("You have %d pending join request(s) to review.\n\n",
                   pending);
        }
        printf("1. Browse Project Posts\n");
        printf("2. Post a New Project\n");
        printf("3. Send a Join Request\n");
        printf("4. Review Join Requests (approve / reject)\n");
        printf("5. My Join Requests\n");
        printf("6. Back to Emergency Pillar menu\n\n");

        choice = ask_number("Enter your choice: ", 1, 6);
        switch (choice) {
        case -2: return 0;
        case 1:  list_projects(user);                     break;
        case 2:  if (!post_project(user)) return 0;       break;
        case 3:  if (!request_join(user)) return 0;       break;
        case 4:  if (!review_requests(user)) return 0;    break;
        case 5:  show_my_requests(user);                  break;
        case 6:  return 1;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Emergency Pillar menu                                               */
/* ------------------------------------------------------------------ */
static void print_emergency_menu(void)
{
    printf("\n====================================\n");
    printf("           EMERGENCY PILLAR\n");
    printf("====================================\n\n");
    printf("1. Dispatch Campus Ambulance\n");
    printf("2. Request E-cart Transport\n");
    printf("3. Access Blood Service\n");
    printf("4. Student Project Collaboration\n");
    printf("5. Back to Main Dashboard\n\n");
    printf("Enter your choice: ");
    fflush(stdout);
}

int emergency_menu(void)
{
    char user[ID_SIZE];

    copy_str(user, sizeof(user), login_current_user());
    while (1) {
        print_emergency_menu();
        int choice = read_choice();

        switch (choice) {
        case -2:
            return 0;
        case 1:
            if (!dispatch_ambulance()) return 0;
            break;
        case 2:
            if (!request_ecart()) return 0;
            break;
        case 3:
            if (!access_blood_service()) return 0;
            break;
        case 4:
            if (!project_collaboration(user)) return 0;
            break;
        case 5:
            return 1;
        default:
            printf("\nInvalid choice. Please enter a number from 1 to 5.\n");
            break;
        }
    }
}
