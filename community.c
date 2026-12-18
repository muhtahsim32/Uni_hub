/*
 * community.c
 * Community Pillar: Manage Meetups and Buy and Sell.
 * DEMONSTRATION system: all data is kept in memory while the program runs.
 * No real payment is made and nothing is delivered.
 * Do NOT add a main() function here.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "community.h"
#include "login.h"

#define INPUT_SIZE   64
#define ID_SIZE      32
#define TITLE_SIZE   64
#define VENUE_SIZE   64
#define WHEN_SIZE    40
#define DESC_SIZE    160
#define CONTACT_SIZE 32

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

/* Valid phone: optional '+', then 10 to 15 digits. Kept as a string. */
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

/* Asks until a valid contact number is typed. Returns 0 if input ended. */
static int ask_contact(const char *prompt, char *buffer, size_t size)
{
    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (!read_line(buffer, size)) {
            return 0;
        }
        trim(buffer);
        if (is_valid_contact(buffer)) {
            return 1;
        }
        printf("Invalid contact number. Use 10 to 15 digits only "
               "(example: 01712345678).\n");
    }
}

/* Case-insensitive "text contains keyword". */
static int contains_ci(const char *text, const char *keyword)
{
    size_t tl = strlen(text);
    size_t kl = strlen(keyword);

    if (kl == 0) {
        return 1;
    }
    for (size_t i = 0; i + kl <= tl; i++) {
        size_t j = 0;
        while (j < kl &&
               tolower((unsigned char)text[i + j]) ==
               tolower((unsigned char)keyword[j])) {
            j++;
        }
        if (j == kl) {
            return 1;
        }
    }
    return 0;
}

/* ================================================================== */
/* PART 1: MANAGE MEETUPS                                              */
/* Flow: create a meetup -> others join -> organizer can cancel it.    */
/* ================================================================== */
#define MAX_MEETUPS   30
#define MAX_ATTENDEES 10

typedef struct {
    char organizer[ID_SIZE];
    char title[TITLE_SIZE];
    char venue[VENUE_SIZE];
    char when[WHEN_SIZE];
    char description[DESC_SIZE];
    int  capacity;                         /* max people, organizer incl. */
    int  count;                            /* current people              */
    char attendees[MAX_ATTENDEES][ID_SIZE];/* attendees[0] = organizer    */
    int  cancelled;
} Meetup;

static Meetup meetups[MAX_MEETUPS];
static int    meetup_count = 0;

static int is_attending(const Meetup *m, const char *user)
{
    for (int i = 0; i < m->count; i++) {
        if (strcmp(m->attendees[i], user) == 0) {
            return i;
        }
    }
    return -1;
}

static void add_sample_meetup(const char *organizer, const char *title,
                              const char *venue, const char *when,
                              const char *desc, int capacity)
{
    Meetup *m = &meetups[meetup_count++];

    copy_str(m->organizer, ID_SIZE, organizer);
    copy_str(m->title, TITLE_SIZE, title);
    copy_str(m->venue, VENUE_SIZE, venue);
    copy_str(m->when, WHEN_SIZE, when);
    copy_str(m->description, DESC_SIZE, desc);
    m->capacity = capacity;
    copy_str(m->attendees[0], ID_SIZE, organizer);
    m->count = 1;
    m->cancelled = 0;
}

static void meetup_load_samples(void)
{
    static int loaded = 0;

    if (loaded) {
        return;
    }
    loaded = 1;
    add_sample_meetup("253-35-082", "C Programming Study Circle",
                      "Library, Room 3", "Friday 4:00 PM",
                      "Practice pointers and file handling together.", 6);
    add_sample_meetup("253-35-130", "Campus Photography Walk",
                      "Main Gate", "Saturday 9:00 AM",
                      "Casual walk around campus with cameras or phones.", 8);
}

static void show_meetup(int index, const char *user)
{
    const Meetup *m = &meetups[index];
    const char *tag = "";

    if (strcmp(m->organizer, user) == 0) {
        tag = "  (your meetup)";
    } else if (is_attending(m, user) >= 0) {
        tag = "  (you joined)";
    }
    printf("\n%d. %s%s\n", index + 1, m->title, tag);
    printf("   Organizer : %s\n", m->organizer);
    printf("   Venue     : %s\n", m->venue);
    printf("   When      : %s\n", m->when);
    printf("   About     : %s\n", m->description);
    printf("   People    : %d / %d%s\n", m->count, m->capacity,
           m->count >= m->capacity ? "  [FULL]" : "");
}

/* Lists meetups that are not cancelled. Returns how many were shown. */
static int list_meetups(const char *user)
{
    int shown = 0;

    for (int i = 0; i < meetup_count; i++) {
        if (meetups[i].cancelled) {
            continue;
        }
        if (shown == 0) {
            printf("\n====================================\n");
            printf("        UPCOMING MEETUPS\n");
            printf("====================================\n");
        }
        show_meetup(i, user);
        shown++;
    }
    if (shown == 0) {
        printf("\nNo meetups have been created yet.\n");
    }
    return shown;
}

/* Returns 1 normally, 0 if the input ended. */
static int create_meetup(const char *user)
{
    Meetup *m;
    int capacity;

    if (meetup_count >= MAX_MEETUPS) {
        printf("\nError: meetup storage is full (maximum %d).\n", MAX_MEETUPS);
        return 1;
    }

    printf("\n====================================\n");
    printf("         CREATE A NEW MEETUP\n");
    printf("====================================\n\n");

    m = &meetups[meetup_count];
    if (!ask_text("Meetup title: ", m->title, sizeof(m->title))) return 0;
    if (!ask_text("Venue: ", m->venue, sizeof(m->venue))) return 0;
    if (!ask_text("Day and time (example: Friday 4:00 PM): ", m->when,
                  sizeof(m->when))) return 0;
    if (!ask_text("Short description: ", m->description,
                  sizeof(m->description))) return 0;
    capacity = ask_number("Max people including you (2-10): ", 2,
                          MAX_ATTENDEES);
    if (capacity == -2) return 0;

    copy_str(m->organizer, ID_SIZE, user);
    m->capacity = capacity;
    copy_str(m->attendees[0], ID_SIZE, user);
    m->count = 1;
    m->cancelled = 0;
    meetup_count++;

    printf("\nMeetup \"%s\" created successfully!\n", m->title);
    printf("Other students can now join it.\n");
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int join_meetup(const char *user)
{
    int choice;
    Meetup *m;

    if (list_meetups(user) == 0) {
        return 1;
    }
    choice = ask_number("\nEnter meetup number to join (0 to cancel): ", 0,
                        meetup_count);
    if (choice == -2) return 0;
    if (choice == 0) {
        printf("Cancelled.\n");
        return 1;
    }

    m = &meetups[choice - 1];
    if (m->cancelled) {
        printf("\nThis meetup has been cancelled.\n");
    } else if (is_attending(m, user) >= 0) {
        printf("\nYou are already part of this meetup.\n");
    } else if (m->count >= m->capacity) {
        printf("\nSorry, this meetup is already full.\n");
    } else {
        copy_str(m->attendees[m->count], ID_SIZE, user);
        m->count++;
        printf("\nYou joined \"%s\" (%d/%d people).\n", m->title, m->count,
               m->capacity);
        printf("See you at %s, %s.\n", m->venue, m->when);
    }
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int leave_meetup(const char *user)
{
    int shown = 0;
    int choice;
    Meetup *m;
    int pos;

    printf("\n====================================\n");
    printf("      MEETUPS YOU HAVE JOINED\n");
    printf("====================================\n");
    for (int i = 0; i < meetup_count; i++) {
        if (!meetups[i].cancelled &&
            strcmp(meetups[i].organizer, user) != 0 &&
            is_attending(&meetups[i], user) >= 0) {
            show_meetup(i, user);
            shown++;
        }
    }
    if (shown == 0) {
        printf("\nYou have not joined anyone else's meetup.\n");
        return 1;
    }

    choice = ask_number("\nEnter meetup number to leave (0 to cancel): ", 0,
                        meetup_count);
    if (choice == -2) return 0;
    if (choice == 0) return 1;

    m = &meetups[choice - 1];
    pos = is_attending(m, user);
    if (m->cancelled || pos < 0 || strcmp(m->organizer, user) == 0) {
        printf("\nYou cannot leave that meetup.\n");
        return 1;
    }
    for (int i = pos; i < m->count - 1; i++) {
        copy_str(m->attendees[i], ID_SIZE, m->attendees[i + 1]);
    }
    m->count--;
    printf("\nYou left \"%s\".\n", m->title);
    return 1;
}

static void my_meetups(const char *user)
{
    int shown = 0;

    printf("\n====================================\n");
    printf("            MY MEETUPS\n");
    printf("====================================\n");
    for (int i = 0; i < meetup_count; i++) {
        const Meetup *m = &meetups[i];
        if (is_attending(m, user) < 0) {
            continue;
        }
        show_meetup(i, user);
        if (m->cancelled) {
            printf("   Status    : CANCELLED\n");
        }
        if (strcmp(m->organizer, user) == 0 && !m->cancelled) {
            printf("   Attendees :");
            for (int k = 0; k < m->count; k++) {
                printf(" %s%s", m->attendees[k], k < m->count - 1 ? "," : "");
            }
            printf("\n");
        }
        shown++;
    }
    if (shown == 0) {
        printf("\nYou have no meetups yet.\n");
    }
}

/* Returns 1 normally, 0 if the input ended. */
static int cancel_meetup(const char *user)
{
    int shown = 0;
    int choice, confirm;
    Meetup *m;

    printf("\n====================================\n");
    printf("      CANCEL ONE OF MY MEETUPS\n");
    printf("====================================\n");
    for (int i = 0; i < meetup_count; i++) {
        if (!meetups[i].cancelled &&
            strcmp(meetups[i].organizer, user) == 0) {
            show_meetup(i, user);
            shown++;
        }
    }
    if (shown == 0) {
        printf("\nYou have no active meetups to cancel.\n");
        return 1;
    }

    choice = ask_number("\nEnter meetup number to cancel (0 to go back): ", 0,
                        meetup_count);
    if (choice == -2) return 0;
    if (choice == 0) return 1;

    m = &meetups[choice - 1];
    if (m->cancelled || strcmp(m->organizer, user) != 0) {
        printf("\nThat is not one of your active meetups.\n");
        return 1;
    }
    confirm = ask_number("1. Yes, cancel it   2. No : ", 1, 2);
    if (confirm == -2) return 0;
    if (confirm == 1) {
        m->cancelled = 1;
        printf("\nMeetup \"%s\" has been cancelled.\n", m->title);
    } else {
        printf("\nNo change made.\n");
    }
    return 1;
}

/* Returns 1 for "back", 0 if the input ended. */
static int manage_meetups(const char *user)
{
    meetup_load_samples();

    while (1) {
        int choice;

        printf("\n====================================\n");
        printf("          MANAGE MEETUPS\n");
        printf("====================================\n\n");
        printf("1. Browse Meetups\n");
        printf("2. Create a Meetup\n");
        printf("3. Join a Meetup\n");
        printf("4. Leave a Meetup\n");
        printf("5. My Meetups\n");
        printf("6. Cancel My Meetup\n");
        printf("7. Back to Community Pillar menu\n\n");

        choice = ask_number("Enter your choice: ", 1, 7);
        switch (choice) {
        case -2: return 0;
        case 1:  list_meetups(user);                  break;
        case 2:  if (!create_meetup(user)) return 0;  break;
        case 3:  if (!join_meetup(user)) return 0;    break;
        case 4:  if (!leave_meetup(user)) return 0;   break;
        case 5:  my_meetups(user);                    break;
        case 6:  if (!cancel_meetup(user)) return 0;  break;
        case 7:  return 1;
        }
    }
}

/* ================================================================== */
/* PART 2: BUY AND SELL                                                */
/* Flow: post an item -> others browse / search -> buy -> seller's     */
/* contact is shown. The seller can mark an item sold or remove it.    */
/* ================================================================== */
#define MAX_LISTINGS 50
#define MAX_PRICE    10000000

#define ITEM_ACTIVE  0
#define ITEM_SOLD    1
#define ITEM_REMOVED 2

typedef struct {
    char seller[ID_SIZE];
    char title[TITLE_SIZE];
    char description[DESC_SIZE];
    char contact[CONTACT_SIZE];    /* seller phone, kept as a string */
    int  price;                    /* in Taka                        */
    int  status;                   /* ITEM_ACTIVE / SOLD / REMOVED   */
    char buyer[ID_SIZE];           /* empty until the item is bought */
} Listing;

static Listing listings[MAX_LISTINGS];
static int     listing_count = 0;

static const char *item_status_text(int status)
{
    if (status == ITEM_SOLD) return "Sold";
    if (status == ITEM_REMOVED) return "Removed";
    return "Available";
}

static void add_sample_listing(const char *seller, const char *title,
                               const char *desc, int price,
                               const char *contact)
{
    Listing *l = &listings[listing_count++];

    copy_str(l->seller, ID_SIZE, seller);
    copy_str(l->title, TITLE_SIZE, title);
    copy_str(l->description, DESC_SIZE, desc);
    copy_str(l->contact, CONTACT_SIZE, contact);
    l->price = price;
    l->status = ITEM_ACTIVE;
    l->buyer[0] = '\0';
}

static void listing_load_samples(void)
{
    static int loaded = 0;

    if (loaded) {
        return;
    }
    loaded = 1;
    add_sample_listing("253-35-503", "Data Structures Textbook",
                       "Good condition, a few highlighted pages.", 450,
                       "01711111111");
    add_sample_listing("253-35-082", "Scientific Calculator",
                       "Casio fx-991, works perfectly.", 900,
                       "01822222222");
    add_sample_listing("253-35-130", "Study Desk Lamp",
                       "LED lamp with USB charging, barely used.", 600,
                       "01933333333");
}

static void show_listing(int index, const char *user)
{
    const Listing *l = &listings[index];

    printf("\n%d. %s%s\n", index + 1, l->title,
           strcmp(l->seller, user) == 0 ? "  (your item)" : "");
    printf("   Price  : %d Taka\n", l->price);
    printf("   About  : %s\n", l->description);
    printf("   Seller : %s\n", l->seller);
    printf("   Status : %s\n", item_status_text(l->status));
}

/* Lists available items matching the keyword (empty = all). Returns the
 * number shown. */
static int list_items(const char *user, const char *keyword)
{
    int shown = 0;

    for (int i = 0; i < listing_count; i++) {
        const Listing *l = &listings[i];
        if (l->status != ITEM_ACTIVE) {
            continue;
        }
        if (!contains_ci(l->title, keyword) &&
            !contains_ci(l->description, keyword)) {
            continue;
        }
        if (shown == 0) {
            printf("\n====================================\n");
            printf("         ITEMS FOR SALE\n");
            printf("====================================\n");
        }
        show_listing(i, user);
        shown++;
    }
    if (shown == 0) {
        printf("\nNo available items found.\n");
    }
    return shown;
}

/* Returns 1 normally, 0 if the input ended. */
static int search_items(const char *user)
{
    char keyword[INPUT_SIZE];

    if (!ask_text("\nSearch keyword (example: book): ", keyword,
                  sizeof(keyword))) {
        return 0;
    }
    list_items(user, keyword);
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int post_item(const char *user)
{
    Listing *l;
    int price;

    if (listing_count >= MAX_LISTINGS) {
        printf("\nError: listing storage is full (maximum %d).\n",
               MAX_LISTINGS);
        return 1;
    }

    printf("\n====================================\n");
    printf("          POST AN ITEM TO SELL\n");
    printf("====================================\n\n");

    l = &listings[listing_count];
    if (!ask_text("Item name: ", l->title, sizeof(l->title))) return 0;
    if (!ask_text("Short description: ", l->description,
                  sizeof(l->description))) return 0;
    price = ask_number("Price in Taka (1-10000000): ", 1, MAX_PRICE);
    if (price == -2) return 0;
    if (!ask_contact("Your contact number: ", l->contact,
                     sizeof(l->contact))) return 0;

    copy_str(l->seller, ID_SIZE, user);
    l->price = price;
    l->status = ITEM_ACTIVE;
    l->buyer[0] = '\0';
    listing_count++;

    printf("\nItem \"%s\" posted successfully!\n", l->title);
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int buy_item(const char *user)
{
    int choice, confirm;
    Listing *l;

    if (list_items(user, "") == 0) {
        return 1;
    }
    choice = ask_number("\nEnter item number to buy (0 to cancel): ", 0,
                        listing_count);
    if (choice == -2) return 0;
    if (choice == 0) {
        printf("Cancelled.\n");
        return 1;
    }

    l = &listings[choice - 1];
    if (l->status != ITEM_ACTIVE) {
        printf("\nSorry, this item is not available.\n");
        return 1;
    }
    if (strcmp(l->seller, user) == 0) {
        printf("\nYou cannot buy your own item.\n");
        return 1;
    }

    printf("\nYou are buying \"%s\" for %d Taka.\n", l->title, l->price);
    confirm = ask_number("1. Confirm   2. Cancel : ", 1, 2);
    if (confirm == -2) return 0;
    if (confirm == 2) {
        printf("\nPurchase cancelled.\n");
        return 1;
    }

    l->status = ITEM_SOLD;
    copy_str(l->buyer, ID_SIZE, user);
    printf("\nPurchase confirmed!\n\n");
    printf("Item    : %s\n", l->title);
    printf("Price   : %d Taka\n", l->price);
    printf("Seller  : %s\n", l->seller);
    printf("Contact : %s\n\n", l->contact);
    printf("Please contact the seller to arrange the meeting and payment.\n");
    printf("(Demo system: no real payment was made.)\n");
    return 1;
}

/* Returns 1 normally, 0 if the input ended. */
static int my_listings(const char *user)
{
    int shown = 0;
    int choice, action;
    Listing *l;

    printf("\n====================================\n");
    printf("            MY LISTINGS\n");
    printf("====================================\n");
    for (int i = 0; i < listing_count; i++) {
        if (strcmp(listings[i].seller, user) == 0) {
            show_listing(i, user);
            if (listings[i].status == ITEM_SOLD) {
                printf("   Buyer  : %s\n", listings[i].buyer[0] != '\0'
                       ? listings[i].buyer : "(sold outside the app)");
            }
            shown++;
        }
    }
    if (shown == 0) {
        printf("\nYou have not posted any item yet.\n");
        return 1;
    }

    choice = ask_number("\nEnter item number to manage (0 to go back): ", 0,
                        listing_count);
    if (choice == -2) return 0;
    if (choice == 0) return 1;

    l = &listings[choice - 1];
    if (strcmp(l->seller, user) != 0) {
        printf("\nThat is not your item.\n");
        return 1;
    }
    if (l->status != ITEM_ACTIVE) {
        printf("\nThis item is already %s.\n",
               l->status == ITEM_SOLD ? "sold" : "removed");
        return 1;
    }

    printf("\n1. Mark as sold\n2. Remove listing\n0. Cancel\n\n");
    action = ask_number("Enter your choice: ", 0, 2);
    if (action == -2) return 0;
    if (action == 1) {
        l->status = ITEM_SOLD;
        printf("\n\"%s\" marked as sold.\n", l->title);
    } else if (action == 2) {
        l->status = ITEM_REMOVED;
        printf("\n\"%s\" removed from the marketplace.\n", l->title);
    } else {
        printf("\nNo change made.\n");
    }
    return 1;
}

static void my_purchases(const char *user)
{
    int shown = 0;

    printf("\n====================================\n");
    printf("            MY PURCHASES\n");
    printf("====================================\n");
    for (int i = 0; i < listing_count; i++) {
        if (strcmp(listings[i].buyer, user) == 0) {
            printf("\nItem    : %s\n", listings[i].title);
            printf("Price   : %d Taka\n", listings[i].price);
            printf("Seller  : %s\n", listings[i].seller);
            printf("Contact : %s\n", listings[i].contact);
            shown++;
        }
    }
    if (shown == 0) {
        printf("\nYou have not bought anything yet.\n");
    }
}

/* Returns 1 for "back", 0 if the input ended. */
static int buy_and_sell(const char *user)
{
    listing_load_samples();

    while (1) {
        int choice;

        printf("\n====================================\n");
        printf("            BUY AND SELL\n");
        printf("====================================\n\n");
        printf("1. Browse Items for Sale\n");
        printf("2. Search Items\n");
        printf("3. Post an Item to Sell\n");
        printf("4. Buy an Item\n");
        printf("5. My Listings (mark sold / remove)\n");
        printf("6. My Purchases\n");
        printf("7. Back to Community Pillar menu\n\n");

        choice = ask_number("Enter your choice: ", 1, 7);
        switch (choice) {
        case -2: return 0;
        case 1:  list_items(user, "");               break;
        case 2:  if (!search_items(user)) return 0;  break;
        case 3:  if (!post_item(user)) return 0;     break;
        case 4:  if (!buy_item(user)) return 0;      break;
        case 5:  if (!my_listings(user)) return 0;   break;
        case 6:  my_purchases(user);                 break;
        case 7:  return 1;
        }
    }
}

/* ================================================================== */
/* Community Pillar menu                                               */
/* ================================================================== */
static void print_community_menu(void)
{
    printf("\n====================================\n");
    printf("           COMMUNITY PILLAR\n");
    printf("====================================\n\n");
    printf("1. Manage Meetups\n");
    printf("2. Buy and Sell\n");
    printf("3. Back to Main Dashboard\n\n");
    printf("Enter your choice: ");
    fflush(stdout);
}

int community_menu(void)
{
    char user[ID_SIZE];

    copy_str(user, sizeof(user), login_current_user());
    while (1) {
        print_community_menu();
        int choice = read_choice();

        switch (choice) {
        case -2:
            return 0;
        case 1:
            if (!manage_meetups(user)) return 0;
            break;
        case 2:
            if (!buy_and_sell(user)) return 0;
            break;
        case 3:
            return 1;
        default:
            printf("\nInvalid choice. Please enter a number from 1 to 3.\n");
            break;
        }
    }
}