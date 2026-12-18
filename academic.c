/* ======================================================================
   academic_pillar.c  -  Uni-Hub Academic Pillar (module version)

   This file has NO main(). Add it to your project together with
   academic_pillar.h, then call from your own main file:

       academic_init();   once at program start
       academic_menu();   when the user picks "Academic Pillar"

   All other functions and variables are static (private to this file),
   so they cannot clash with names in your other .c files.
   ====================================================================== */

/* ======================================================================
   PART 1: Header Files, Constants, and Structure Definitions
   ====================================================================== */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>   /* system(), remove() */
#include "academic.h"
#include "login.h"

#define TEXT_SIZE       50
#define QUESTION_SIZE   200   /* maximum length of a question           */
#define MAX_NOTES       50    /* maximum number of note records         */
#define MAX_TUTORS      20    /* maximum number of tutor slots          */
#define MAX_EQUIPMENT   20    /* maximum number of equipment types      */
#define MAX_RENTALS     50    /* maximum number of rental records       */
#define MAX_QUESTIONS   100   /* maximum number of submitted questions  */
#define DEPARTMENT_COUNT 5    /* number of departments in Q/NA          */
#define BATCH_COUNT      4    /* number of batches in Q/NA              */
#define MAX_MENTORS          10   /* maximum number of mentors              */
#define MAX_MENTOR_REQUESTS  50   /* maximum number of mentorship requests  */

/* ---- AI Tutor settings (local Llama through Ollama) ---- */
#define MODEL_SIZE        40
#define AI_DEFAULT_MODEL  "llama3.2"          /* change here or in the menu */
#define AI_PROMPT_FILE    "unihub_ai_prompt.tmp"
#define AI_REPLY_FILE     "unihub_ai_reply.tmp"
#ifdef _WIN32
#define NULL_DEVICE "NUL"
#else
#define NULL_DEVICE "/dev/null"
#endif

#define MENTOR_PENDING   0
#define MENTOR_ACCEPTED  1
#define MENTOR_DECLINED  2

/* A structure groups related information into one record. */
struct Note {
    char title[TEXT_SIZE];
    char subject[TEXT_SIZE];      /* subject / course                   */
    char department[TEXT_SIZE];
    int  semester;
    char uploader[TEXT_SIZE];
    char fileName[TEXT_SIZE];     /* only a name; no real file stored   */
};

struct Tutor {
    char name[TEXT_SIZE];
    char subject[TEXT_SIZE];
    char slot[TEXT_SIZE];         /* available day/time                 */
    int  isBooked;                /* 0 = available, 1 = booked          */
    char bookedBy[TEXT_SIZE];     /* name of the student who booked     */
};

struct Equipment {
    char name[TEXT_SIZE];
    int  totalQuantity;
    int  availableQuantity;
};

struct Rental {
    int  equipmentIndex;          /* position in the equipment array    */
    char renterName[TEXT_SIZE];
    int  isActive;                /* 1 = Rented, 0 = Returned           */
};

struct Question {
    int  departmentIndex;         /* position in departmentNames array  */
    int  batch;                   /* 2024, 2025, 2026 or 2027           */
    char text[QUESTION_SIZE];
};

struct Mentor {
    char name[TEXT_SIZE];
    char userId[TEXT_SIZE];       /* login ID, empty if not a demo account */
    char department[TEXT_SIZE];
    char expertise[TEXT_SIZE];
    int  batch;
};

struct MentorRequest {
    int  mentorIndex;             /* position in the mentors array      */
    char juniorId[TEXT_SIZE];     /* User ID of the junior student      */
    char topic[QUESTION_SIZE];
    int  status;                  /* MENTOR_PENDING / ACCEPTED / DECLINED */
};

/* ======================================================================
   PART 2: Global Arrays and Initial Sample Data
   ====================================================================== */
static struct Note      notes[MAX_NOTES];
static struct Tutor     tutors[MAX_TUTORS];
static struct Equipment equipmentList[MAX_EQUIPMENT];
static struct Rental    rentals[MAX_RENTALS];
static struct Question  questions[MAX_QUESTIONS];

/* Counters: how many records are currently stored in each array. */
static int noteCount      = 0;
static int tutorCount     = 0;
static int equipmentCount = 0;
static int rentalCount    = 0;
static int questionCount  = 0;

static struct Mentor        mentors[MAX_MENTORS];
static struct MentorRequest mentorRequests[MAX_MENTOR_REQUESTS];
static int  mentorCount        = 0;
static int  mentorRequestCount = 0;
static char currentUser[TEXT_SIZE] = "Unknown";   /* logged-in User ID */
static char aiModel[MODEL_SIZE]    = AI_DEFAULT_MODEL;

/* Fixed lists used by Q/NA (SRS: Department Select -> Batch Select). */
static char departmentNames[DEPARTMENT_COUNT][TEXT_SIZE] = {
    "Computer Science",
    "Software Engineering",
    "Civil Engineering",
    "Law",
    "Electrical Engineering"
};
static int batchYears[BATCH_COUNT] = {2024, 2025, 2026, 2027};

/* ---- Function prototypes (so functions can be used before they are
        written further down the file) ---- */
static void clearInputLine(void);
static void readText(char prompt[], char text[], int size);
static int  readNumber(char prompt[], int min, int max);
static void makeLowercase(char source[], char result[]);
static int  containsText(char text[], char keyword[]);

static void loadSampleData(void);
static void addSampleNote(char title[], char subject[], char department[],
                   int semester, char uploader[], char fileName[]);
static void addSampleTutor(char name[], char subject[], char slot[]);
static void addSampleEquipment(char name[], int quantity);

static void showMainMenu(void);
static void showSummary(void);

static void findNotesMenu(void);
static void showNoteHeader(void);
static void showNoteRow(int index);
static void viewAllNotes(void);
static void searchNotes(int mode);
static void addNote(void);

static void tutorMenu(void);
static void showTutors(int onlyAvailable);
static void bookTutor(void);
static void viewBookings(void);

static void equipmentMenu(void);
static void showEquipment(void);
static void recordRental(int equipmentIndex, char renterName[]);
static void rentEquipment(void);
static void returnEquipment(void);
static void showRentals(void);

static void qnaMenu(void);
static int  selectDepartment(void);
static int  selectBatch(void);
static void askQuestion(void);
static void showQuestions(int filterOn, int departmentIndex, int batch);
static void loadSampleMentors(void);
static void viewQuestionsForGroup(void);

/* ======================================================================
   PART 3: Input Helper Functions
   ====================================================================== */

/* Throws away any leftover characters on the current input line. */
static void clearInputLine(void)
{
    int ch;
    do {
        ch = getchar();
    } while (ch != '\n' && ch != EOF);
}

/* Reads a line of text (spaces allowed). Repeats until it is not empty. */
static void readText(char prompt[], char text[], int size)
{
    int done = 0;

    while (!done) {
        printf("%s", prompt);
        if (fgets(text, size, stdin) == NULL) {
            strcpy(text, "Unknown");      /* input ended unexpectedly   */
            return;
        }
        if (strchr(text, '\n') != NULL) {
            text[strcspn(text, "\n")] = '\0';   /* remove the Enter key */
        } else {
            clearInputLine();    /* input was too long: drop the extra  */
        }
        if (text[0] == '\0') {
            printf("Input cannot be empty. Please try again.\n");
        } else {
            done = 1;
        }
    }
}

/* Reads a whole number between min and max. Repeats until valid. */
static int readNumber(char prompt[], int min, int max)
{
    char line[50];
    int value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;                   /* input ended: go back/exit  */
        }
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Please enter a number from %d to %d.\n",
               min, max);
    }
}

/* Copies source into result, turning every letter into lowercase. */
static void makeLowercase(char source[], char result[])
{
    int i = 0;
    while (source[i] != '\0' && i < QUESTION_SIZE - 1) {
        result[i] = (char)tolower((unsigned char)source[i]);
        i++;
    }
    result[i] = '\0';
}

/* Returns 1 if 'text' contains 'keyword' (ignoring upper/lower case). */
static int containsText(char text[], char keyword[])
{
    char textLower[QUESTION_SIZE];
    char keywordLower[QUESTION_SIZE];

    makeLowercase(text, textLower);
    makeLowercase(keyword, keywordLower);

    if (strstr(textLower, keywordLower) != NULL) {
        return 1;
    }
    return 0;
}

/* ---- Helper functions used only to fill sample data at startup ---- */
static void addSampleNote(char title[], char subject[], char department[],
                   int semester, char uploader[], char fileName[])
{
    strcpy(notes[noteCount].title, title);
    strcpy(notes[noteCount].subject, subject);
    strcpy(notes[noteCount].department, department);
    notes[noteCount].semester = semester;
    strcpy(notes[noteCount].uploader, uploader);
    strcpy(notes[noteCount].fileName, fileName);
    noteCount++;
}

static void addSampleTutor(char name[], char subject[], char slot[])
{
    strcpy(tutors[tutorCount].name, name);
    strcpy(tutors[tutorCount].subject, subject);
    strcpy(tutors[tutorCount].slot, slot);
    tutors[tutorCount].isBooked = 0;
    strcpy(tutors[tutorCount].bookedBy, "-");
    tutorCount++;
}

static void addSampleEquipment(char name[], int quantity)
{
    strcpy(equipmentList[equipmentCount].name, name);
    equipmentList[equipmentCount].totalQuantity = quantity;
    equipmentList[equipmentCount].availableQuantity = quantity;
    equipmentCount++;
}

/* Fills the arrays with a few records so every feature can be tested. */
static void loadSampleData(void)
{
    /* Notes */
    addSampleNote("Data Structures Lecture 1-5", "Data Structures",
                  "Computer Science", 3, "Rafi", "DS_Lecture_1_5.pdf");
    addSampleNote("Calculus Midterm Summary", "Calculus",
                  "Software Engineering", 1, "Nadia", "Calculus_Midterm.pdf");
    addSampleNote("Circuit Analysis Week 3", "Circuit Analysis",
                  "Electrical Engineering", 2, "Imran", "Circuits_Week3.docx");
    addSampleNote("Contract Law Basics", "Contract Law",
                  "Law", 4, "Sadia", "ContractLaw_Basics.pdf");

    /* Tutors (each record = one tutor + one time slot) */
    addSampleTutor("Rafi Ahmed", "Data Structures", "Sunday 4:00 PM");
    addSampleTutor("Nadia Karim", "Calculus", "Monday 2:00 PM");
    addSampleTutor("Imran Hossain", "Programming in C", "Tuesday 3:30 PM");
    addSampleTutor("Sadia Rahman", "Physics", "Wednesday 11:00 AM");
    /* Pre-book the last slot so "already booked" can be tested at once. */
    tutors[3].isBooked = 1;
    strcpy(tutors[3].bookedBy, "Demo Student");

    /* Equipment */
    addSampleEquipment("Digital Multimeter", 3);
    addSampleEquipment("DSLR Camera", 2);
    addSampleEquipment("Projector", 1);
    addSampleEquipment("Oscilloscope", 1);
    /* Rent the only Oscilloscope so "not available" can be tested. */
    recordRental(3, "Demo Student");

    /* One sample question: Computer Science, batch 2025 */
    questions[0].departmentIndex = 0;
    questions[0].batch = 2025;
    strcpy(questions[0].text, "Which chapters will the Data Structures quiz cover?");
    questionCount = 1;

    loadSampleMentors();
}

/* ======================================================================
   PART 4: Main Menu
   ====================================================================== */
static void showMainMenu(void)
{
    printf("\n========== UNI-HUB SUPER-APP ==========\n");
    printf("             ACADEMIC PILLAR\n");
    printf("1. Find Notes\n");
    printf("2. My Tutor\n");
    printf("3. Equipment Rental\n");
    printf("4. Q/NA\n");
    printf("5. View Academic Summary\n");
    printf("6. AI Tutor (Llama)\n");
    printf("7. Mentor Connect\n");
    printf("0. Back\n");
    printf("=======================================\n");
}

/* Shows simple counts of everything stored in the program. */
static void showSummary(void)
{
    int i;
    int bookedTutors = 0;
    int availableUnits = 0;
    int activeRentals = 0;

    for (i = 0; i < tutorCount; i++) {
        if (tutors[i].isBooked == 1) {
            bookedTutors++;
        }
    }
    for (i = 0; i < equipmentCount; i++) {
        availableUnits = availableUnits + equipmentList[i].availableQuantity;
    }
    for (i = 0; i < rentalCount; i++) {
        if (rentals[i].isActive == 1) {
            activeRentals++;
        }
    }

    printf("\n----- ACADEMIC SUMMARY -----\n");
    printf("Notes stored         : %d\n", noteCount);
    printf("Tutor slots          : %d (booked: %d, available: %d)\n",
           tutorCount, bookedTutors, tutorCount - bookedTutors);
    printf("Equipment types      : %d\n", equipmentCount);
    printf("Units available      : %d\n", availableUnits);
    printf("Active rentals       : %d\n", activeRentals);
    printf("Questions submitted  : %d\n", questionCount);
    printf("Mentorship requests  : %d\n", mentorRequestCount);
}

/* ======================================================================
   PART 5: Find Notes Functions  (FR-ACAD-002)
   ====================================================================== */
static void findNotesMenu(void)
{
    int choice;

    do {
        printf("\n----- FIND NOTES -----\n");
        printf("1. View all notes\n");
        printf("2. Search by subject/course\n");
        printf("3. Search by department\n");
        printf("4. Search by semester\n");
        printf("5. Add a note record\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1: viewAllNotes();  break;
            case 2: searchNotes(1);  break;   /* mode 1 = subject    */
            case 3: searchNotes(2);  break;   /* mode 2 = department */
            case 4: searchNotes(3);  break;   /* mode 3 = semester   */
            case 5: addNote();       break;
            case 0: break;
        }
    } while (choice != 0);
}

static void showNoteHeader(void)
{
    printf("\n%-3s %-28s %-18s %-22s %-4s %-10s %s\n",
           "No", "Title", "Subject/Course", "Department", "Sem",
           "Uploader", "File name");
}

static void showNoteRow(int index)
{
    printf("%-3d %-28s %-18s %-22s %-4d %-10s %s\n",
           index + 1,
           notes[index].title,
           notes[index].subject,
           notes[index].department,
           notes[index].semester,
           notes[index].uploader,
           notes[index].fileName);
}

static void viewAllNotes(void)
{
    int i;

    if (noteCount == 0) {
        printf("No notes found.\n");
        return;
    }
    showNoteHeader();
    for (i = 0; i < noteCount; i++) {
        showNoteRow(i);
    }
}

/* mode 1 = search subject/course, 2 = department, 3 = semester */
static void searchNotes(int mode)
{
    char keyword[TEXT_SIZE];
    int semester = 0;
    int i;
    int found = 0;
    int match;

    if (mode == 1) {
        readText("Enter subject/course to search: ", keyword, TEXT_SIZE);
    } else if (mode == 2) {
        readText("Enter department to search: ", keyword, TEXT_SIZE);
    } else {
        semester = readNumber("Enter semester (1-12): ", 1, 12);
    }

    for (i = 0; i < noteCount; i++) {
        match = 0;
        if (mode == 1 && containsText(notes[i].subject, keyword)) {
            match = 1;
        } else if (mode == 2 && containsText(notes[i].department, keyword)) {
            match = 1;
        } else if (mode == 3 && notes[i].semester == semester) {
            match = 1;
        }

        if (match == 1) {
            if (found == 0) {
                showNoteHeader();   /* print the heading only once */
            }
            showNoteRow(i);
            found++;
        }
    }

    if (found == 0) {
        printf("No notes found.\n");
    } else {
        printf("%d note(s) found.\n", found);
    }
}

static void addNote(void)
{
    if (noteCount >= MAX_NOTES) {
        printf("Error: Note storage is full (maximum %d notes).\n", MAX_NOTES);
        return;
    }

    printf("\n--- Add a Note Record ---\n");
    printf("(Only a file NAME is stored. No real file is uploaded.)\n");
    readText("Note title: ", notes[noteCount].title, TEXT_SIZE);
    readText("Subject/Course: ", notes[noteCount].subject, TEXT_SIZE);
    readText("Department: ", notes[noteCount].department, TEXT_SIZE);
    notes[noteCount].semester = readNumber("Semester (1-12): ", 1, 12);
    readText("Uploader name: ", notes[noteCount].uploader, TEXT_SIZE);
    readText("File name or description: ", notes[noteCount].fileName, TEXT_SIZE);

    noteCount++;
    printf("Note record added successfully.\n");
}

/* ======================================================================
   PART 6: My Tutor Functions  (FR-ACAD-003)
   ====================================================================== */
static void tutorMenu(void)
{
    int choice;

    do {
        printf("\n----- MY TUTOR -----\n");
        printf("1. View all tutors and availability\n");
        printf("2. View available tutor slots only\n");
        printf("3. Book a tutor\n");
        printf("4. View booking status\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: showTutors(0);   break;
            case 2: showTutors(1);   break;
            case 3: bookTutor();     break;
            case 4: viewBookings();  break;
            case 0: break;
        }
    } while (choice != 0);
}

/* onlyAvailable = 1 shows only free slots, 0 shows every slot. */
static void showTutors(int onlyAvailable)
{
    int i;
    int shown = 0;

    for (i = 0; i < tutorCount; i++) {
        if (onlyAvailable == 1 && tutors[i].isBooked == 1) {
            continue;                 /* skip booked slots */
        }
        if (shown == 0) {
            printf("\n%-3s %-16s %-18s %-20s %-10s %s\n",
                   "No", "Tutor", "Subject", "Day/Time", "Status", "Booked by");
        }
        printf("%-3d %-16s %-18s %-20s %-10s %s\n",
               i + 1,
               tutors[i].name,
               tutors[i].subject,
               tutors[i].slot,
               tutors[i].isBooked ? "Booked" : "Available",
               tutors[i].bookedBy);
        shown++;
    }

    if (shown == 0) {
        printf("No tutor slots to show.\n");
    }
}

static void bookTutor(void)
{
    int choice;
    int index;

    if (tutorCount == 0) {
        printf("No tutors are registered.\n");
        return;
    }

    showTutors(0);
    choice = readNumber("Enter tutor slot number to book (0 to cancel): ",
                        0, tutorCount);
    if (choice == 0) {
        printf("Booking cancelled.\n");
        return;
    }

    index = choice - 1;

    /* Prevent double booking */
    if (tutors[index].isBooked == 1) {
        printf("Error: This tutor slot is already booked by %s.\n",
               tutors[index].bookedBy);
        return;
    }

    readText("Enter your name: ", tutors[index].bookedBy, TEXT_SIZE);
    tutors[index].isBooked = 1;
    printf("Booking successful: %s - %s (%s)\n",
           tutors[index].name, tutors[index].subject, tutors[index].slot);
}

static void viewBookings(void)
{
    int i;
    int found = 0;

    for (i = 0; i < tutorCount; i++) {
        if (tutors[i].isBooked == 1) {
            if (found == 0) {
                printf("\n--- Current Bookings ---\n");
            }
            printf("%d. %s | %s | %s | Booked by: %s | Status: Booked\n",
                   i + 1, tutors[i].name, tutors[i].subject,
                   tutors[i].slot, tutors[i].bookedBy);
            found++;
        }
    }
    if (found == 0) {
        printf("No bookings yet.\n");
    }
}

/* ======================================================================
   PART 7: Equipment Rental Functions  (FR-ACAD-004)
   ====================================================================== */
static void equipmentMenu(void)
{
    int choice;

    do {
        printf("\n----- EQUIPMENT RENTAL -----\n");
        printf("1. View equipment and availability\n");
        printf("2. Rent equipment\n");
        printf("3. Return equipment\n");
        printf("4. View rental status\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: showEquipment();    break;
            case 2: rentEquipment();    break;
            case 3: returnEquipment();  break;
            case 4: showRentals();      break;
            case 0: break;
        }
    } while (choice != 0);
}

static void showEquipment(void)
{
    int i;

    if (equipmentCount == 0) {
        printf("No equipment records.\n");
        return;
    }
    printf("\n%-3s %-20s %-6s %-10s %s\n",
           "No", "Equipment", "Total", "Available", "Status");
    for (i = 0; i < equipmentCount; i++) {
        printf("%-3d %-20s %-6d %-10d %s\n",
               i + 1,
               equipmentList[i].name,
               equipmentList[i].totalQuantity,
               equipmentList[i].availableQuantity,
               equipmentList[i].availableQuantity > 0 ? "Available" : "Unavailable");
    }
}

/* Saves one rental record and reduces the available quantity by 1. */
static void recordRental(int equipmentIndex, char renterName[])
{
    rentals[rentalCount].equipmentIndex = equipmentIndex;
    strcpy(rentals[rentalCount].renterName, renterName);
    rentals[rentalCount].isActive = 1;
    rentalCount++;
    equipmentList[equipmentIndex].availableQuantity--;
}

static void rentEquipment(void)
{
    int choice;
    int index;
    char renterName[TEXT_SIZE];

    if (equipmentCount == 0) {
        printf("No equipment records.\n");
        return;
    }

    showEquipment();
    choice = readNumber("Enter equipment number to rent (0 to cancel): ",
                        0, equipmentCount);
    if (choice == 0) {
        printf("Rental cancelled.\n");
        return;
    }

    index = choice - 1;

    /* Do not allow an unavailable item to be rented */
    if (equipmentList[index].availableQuantity <= 0) {
        printf("Error: Equipment is not available.\n");
        return;
    }
    if (rentalCount >= MAX_RENTALS) {
        printf("Error: Rental records are full (maximum %d).\n", MAX_RENTALS);
        return;
    }

    readText("Enter renter name: ", renterName, TEXT_SIZE);
    recordRental(index, renterName);
    printf("Rental successful: %s rented by %s.\n",
           equipmentList[index].name, renterName);
}

static void showRentals(void)
{
    int i;

    if (rentalCount == 0) {
        printf("No rental records yet.\n");
        return;
    }
    printf("\n%-3s %-20s %-18s %s\n", "No", "Equipment", "Renter", "Status");
    for (i = 0; i < rentalCount; i++) {
        printf("%-3d %-20s %-18s %s\n",
               i + 1,
               equipmentList[rentals[i].equipmentIndex].name,
               rentals[i].renterName,
               rentals[i].isActive ? "Rented" : "Returned");
    }
}

static void returnEquipment(void)
{
    int choice;
    int index;

    if (rentalCount == 0) {
        printf("No rental records yet.\n");
        return;
    }

    showRentals();
    choice = readNumber("Enter rental number to return (0 to cancel): ",
                        0, rentalCount);
    if (choice == 0) {
        printf("Return cancelled.\n");
        return;
    }

    index = choice - 1;
    if (rentals[index].isActive == 0) {
        printf("Error: This item has already been returned.\n");
        return;
    }

    rentals[index].isActive = 0;
    equipmentList[rentals[index].equipmentIndex].availableQuantity++;
    printf("Equipment returned successfully.\n");
}

/* ======================================================================
   PART 8: Q/NA Functions  (FR-ACAD-001, BR-001)
   Flow: Department Select -> Batch Select -> Text Input -> Submit
   ====================================================================== */
static void qnaMenu(void)
{
    int choice;

    do {
        printf("\n----- Q/NA (QUESTION AND ANSWER ROUTING) -----\n");
        printf("1. Ask a question\n");
        printf("2. View all submitted questions\n");
        printf("3. View questions for a Department + Batch\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 3);

        switch (choice) {
            case 1: askQuestion();             break;
            case 2: showQuestions(0, 0, 0);    break;
            case 3: viewQuestionsForGroup();   break;
            case 0: break;
        }
    } while (choice != 0);
}

/* Shows the department list and returns the chosen index (0 to 4). */
static int selectDepartment(void)
{
    int i;
    int choice;

    printf("\nSelect Department:\n");
    for (i = 0; i < DEPARTMENT_COUNT; i++) {
        printf("%d. %s\n", i + 1, departmentNames[i]);
    }
    choice = readNumber("Enter department number: ", 1, DEPARTMENT_COUNT);
    return choice - 1;
}

/* Shows the batch list and returns the chosen year (e.g. 2025). */
static int selectBatch(void)
{
    int i;
    int choice;

    printf("\nSelect Batch:\n");
    for (i = 0; i < BATCH_COUNT; i++) {
        printf("%d. %d\n", i + 1, batchYears[i]);
    }
    choice = readNumber("Enter batch number: ", 1, BATCH_COUNT);
    return batchYears[choice - 1];
}

static void askQuestion(void)
{
    int departmentIndex;
    int batch;
    int confirm;
    char questionText[QUESTION_SIZE];

    if (questionCount >= MAX_QUESTIONS) {
        printf("Error: Question storage is full (maximum %d).\n", MAX_QUESTIONS);
        return;
    }

    departmentIndex = selectDepartment();               /* Step 1 */
    batch = selectBatch();                              /* Step 2 */
    readText("\nType your question: ", questionText, QUESTION_SIZE);  /* Step 3 */

    printf("\nYour question will be routed to: %s, Batch %d\n",
           departmentNames[departmentIndex], batch);
    printf("Question: %s\n", questionText);
    confirm = readNumber("1. Submit   2. Cancel : ", 1, 2);    /* Step 4 */

    if (confirm == 2) {
        printf("Question cancelled.\n");
        return;
    }

    /* Store the question under this Department + Batch combination */
    questions[questionCount].departmentIndex = departmentIndex;
    questions[questionCount].batch = batch;
    strcpy(questions[questionCount].text, questionText);
    questionCount++;

    printf("Question submitted successfully.\n");
}

/* filterOn = 0 shows all questions.
   filterOn = 1 shows only questions that match departmentIndex AND batch. */
static void showQuestions(int filterOn, int departmentIndex, int batch)
{
    int i;
    int shown = 0;

    for (i = 0; i < questionCount; i++) {
        if (filterOn == 1) {
            if (questions[i].departmentIndex != departmentIndex ||
                questions[i].batch != batch) {
                continue;             /* not this Department + Batch */
            }
        }
        if (shown == 0) {
            printf("\n%-3s %-24s %-6s %s\n", "No", "Department", "Batch", "Question");
        }
        printf("%-3d %-24s %-6d %s\n",
               i + 1,
               departmentNames[questions[i].departmentIndex],
               questions[i].batch,
               questions[i].text);
        shown++;
    }

    if (shown == 0) {
        printf("No questions found.\n");
    }
}

static void viewQuestionsForGroup(void)
{
    int departmentIndex;
    int batch;

    departmentIndex = selectDepartment();
    batch = selectBatch();
    printf("\nQuestions for %s, Batch %d:", departmentNames[departmentIndex], batch);
    showQuestions(1, departmentIndex, batch);
}

/* ======================================================================
   PART 8B: AI Tutor (local Llama through Ollama)
   The program runs:   ollama run <model> < prompt file > reply file
   The student's text is written to a file (never put on the command
   line), so special characters cannot break or hijack the command.
   Works the same on Windows and Ubuntu.
   ====================================================================== */
static int modelNameIsSafe(const char name[])
{
    int i;

    if (name[0] == '\0') {
        return 0;
    }
    for (i = 0; name[i] != '\0'; i++) {
        if (!isalnum((unsigned char)name[i]) && name[i] != '.' &&
            name[i] != '-' && name[i] != '_' && name[i] != ':' &&
            name[i] != '/') {
            return 0;
        }
    }
    return 1;
}

/* Returns 1 if the "ollama" command can be run. */
static int ollamaInstalled(void)
{
    return system("ollama --version > " NULL_DEVICE " 2>&1") == 0;
}

/* Prints a text file, removing colour / cursor codes (ESC sequences) and
   carriage returns that Ollama may add. Returns how many characters
   were printed. */
static int printCleanReply(const char fileName[])
{
    FILE *file = fopen(fileName, "rb");
    int ch;
    int printed = 0;

    if (file == NULL) {
        return 0;
    }
    while ((ch = fgetc(file)) != EOF) {
        if (ch == 27) {                       /* ESC: skip the sequence */
            ch = fgetc(file);
            if (ch == '[') {
                while ((ch = fgetc(file)) != EOF && !(ch >= 0x40 && ch <= 0x7E)) {
                }
            }
            continue;
        }
        if (ch == '\r') {
            continue;
        }
        putchar(ch);
        printed++;
    }
    fclose(file);
    return printed;
}

/* Sends one prompt to the model and prints the answer. */
static void askAiModel(const char prompt[])
{
    FILE *file;
    char command[300];
    int status;
    int printed;

    if (!ollamaInstalled()) {
        printf("\nError: Ollama was not found on this computer.\n");
        printf("Install Ollama, then run:  ollama pull %s\n", aiModel);
        return;
    }

    /* Never let "ollama run" silently download a big model. */
    snprintf(command, sizeof(command), "ollama show %s > " NULL_DEVICE " 2>&1",
             aiModel);
    if (system(command) != 0) {
        printf("\nThe model \"%s\" is not installed on this computer.\n", aiModel);
        printf("Install one (about 2 GB for the small one), then try again:\n");
        printf("    ollama pull llama3.2\n");
        printf("Or use option 4 to see installed models and option 5 to pick one.\n");
        return;
    }

    file = fopen(AI_PROMPT_FILE, "w");
    if (file == NULL) {
        printf("Error: could not create a temporary file in this folder.\n");
        return;
    }
    fputs(prompt, file);
    fputc('\n', file);
    fclose(file);

    snprintf(command, sizeof(command), "ollama run %s < %s > %s 2>&1",
             aiModel, AI_PROMPT_FILE, AI_REPLY_FILE);

    printf("\nAI Tutor (%s) is thinking... the first answer can take a while.\n",
           aiModel);
    fflush(stdout);
    status = system(command);

    printf("\n----- AI TUTOR ANSWER -----\n");
    printed = printCleanReply(AI_REPLY_FILE);
    if (printed == 0) {
        printf("(no answer received)");
    }
    printf("\n---------------------------\n");
    if (status != 0) {
        printf("The AI request failed. Check that Ollama is running and that\n");
        printf("the model \"%s\" is installed (use option 4 to list models).\n",
               aiModel);
    } else {
        printf("Note: AI answers can contain mistakes. Check important facts.\n");
    }

    remove(AI_PROMPT_FILE);
    remove(AI_REPLY_FILE);
}

/* mode 1 = answer a question, 2 = explain a topic, 3 = practice quiz */
static void aiAsk(int mode)
{
    char text[QUESTION_SIZE];
    char prompt[QUESTION_SIZE + 300];

    if (mode == 1) {
        readText("\nType your study question: ", text, QUESTION_SIZE);
        snprintf(prompt, sizeof(prompt),
                 "You are a friendly university tutor. Answer clearly and "
                 "briefly in simple English. Give a short example if it "
                 "helps. Question: %s", text);
    } else if (mode == 2) {
        readText("\nWhich topic should I explain? ", text, QUESTION_SIZE);
        snprintf(prompt, sizeof(prompt),
                 "You are a friendly university tutor. Explain this topic "
                 "to a first-year student in simple English, in under 150 "
                 "words, with one easy example. Topic: %s", text);
    } else {
        readText("\nWhich topic do you want to practise? ", text, QUESTION_SIZE);
        snprintf(prompt, sizeof(prompt),
                 "You are a university tutor. Write 3 short practice "
                 "questions about the topic below. After the questions, "
                 "give the answers in a separate Answers section. "
                 "Topic: %s", text);
    }
    askAiModel(prompt);
}

static void aiChangeModel(void)
{
    char name[MODEL_SIZE];

    printf("\nCurrent model: %s\n", aiModel);
    readText("Enter the Ollama model name (example: llama3 or llama3.2): ",
             name, MODEL_SIZE);
    if (!modelNameIsSafe(name)) {
        printf("Error: a model name may use only letters, digits and . - _ : /\n");
        return;
    }
    snprintf(aiModel, sizeof(aiModel), "%s", name);
    printf("Model changed to: %s\n", aiModel);
}

/* Looks at "ollama list" once. If the default model is not installed, it
   switches to the first installed Llama model (or the first model). */
static void autoDetectModel(void)
{
    static int done = 0;
    FILE *file;
    char line[256];
    char name[MODEL_SIZE];
    char first[MODEL_SIZE] = "";
    char llama[MODEL_SIZE] = "";
    size_t defaultLength = strlen(aiModel);
    int found = 0;
    int lineNumber = 0;

    if (done) {
        return;
    }
    done = 1;
    if (!ollamaInstalled()) {
        return;
    }
    if (system("ollama list > " AI_REPLY_FILE " 2>" NULL_DEVICE) != 0) {
        remove(AI_REPLY_FILE);
        return;
    }
    file = fopen(AI_REPLY_FILE, "r");
    if (file == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        lineNumber++;
        if (lineNumber == 1 || sscanf(line, "%39s", name) != 1) {
            continue;                      /* skip the header line */
        }
        if (first[0] == '\0') {
            snprintf(first, sizeof(first), "%s", name);
        }
        if (llama[0] == '\0' && strstr(name, "llama") != NULL) {
            snprintf(llama, sizeof(llama), "%s", name);
        }
        if (strcmp(name, aiModel) == 0 ||
            (strncmp(name, aiModel, defaultLength) == 0 &&
             name[defaultLength] == ':')) {
            found = 1;
        }
    }
    fclose(file);
    remove(AI_REPLY_FILE);

    if (!found) {
        const char *pick = llama[0] != '\0' ? llama : first;
        if (pick[0] != '\0' && modelNameIsSafe(pick)) {
            snprintf(aiModel, sizeof(aiModel), "%s", pick);
            printf("\n(Installed model found: using \"%s\")\n", aiModel);
        }
    }
}

static void aiTutorMenu(void)
{
    int choice;

    autoDetectModel();

    do {
        printf("\n----- AI TUTOR (Llama via Ollama) -----\n");
        printf("Model in use: %s\n", aiModel);
        printf("1. Ask a study question\n");
        printf("2. Explain a topic simply\n");
        printf("3. Practice quiz on a topic\n");
        printf("4. Show installed AI models\n");
        printf("5. Change AI model name\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1: aiAsk(1);        break;
            case 2: aiAsk(2);        break;
            case 3: aiAsk(3);        break;
            case 4:
                printf("\n");
                fflush(stdout);
                if (system("ollama list") != 0) {
                    printf("Error: could not run Ollama. Is it installed?\n");
                }
                break;
            case 5: aiChangeModel(); break;
            case 0: break;
        }
    } while (choice != 0);
}

/* ======================================================================
   PART 8C: Mentor Connect
   A junior student asks a senior mentor for mentorship. The mentor then
   accepts or declines from the "Mentor desk".
   Mentors with a User ID can log in and answer requests (demo).
   ====================================================================== */
static const char *mentorStatusText(int status)
{
    if (status == MENTOR_ACCEPTED) return "Accepted";
    if (status == MENTOR_DECLINED) return "Declined";
    return "Pending";
}

static void loadSampleMentors(void)
{
    static const struct Mentor samples[] = {
        {"Rafi Ahmed",    "253-35-082", "Computer Science",
         "Data Structures, C programming", 2024},
        {"Nadia Karim",   "253-35-130", "Software Engineering",
         "Calculus, career guidance", 2024},
        {"Imran Hossain", "",           "Electrical Engineering",
         "Circuits, lab projects", 2025},
        {"Sadia Rahman",  "",           "Law",
         "Contract law, moot court", 2024}
    };
    int i;

    for (i = 0; i < (int)(sizeof(samples) / sizeof(samples[0])); i++) {
        mentors[mentorCount++] = samples[i];
    }
}

static void showMentors(void)
{
    int i;

    if (mentorCount == 0) {
        printf("No mentors are registered.\n");
        return;
    }
    printf("\n%-3s %-14s %-22s %-6s %s\n", "No", "Mentor", "Department",
           "Batch", "Can guide you in");
    for (i = 0; i < mentorCount; i++) {
        printf("%-3d %-14s %-22s %-6d %s\n", i + 1, mentors[i].name,
               mentors[i].department, mentors[i].batch, mentors[i].expertise);
    }
}

static void requestMentorship(void)
{
    int choice;
    int index;
    int i;

    showMentors();
    choice = readNumber("Enter mentor number (0 to cancel): ", 0, mentorCount);
    if (choice == 0) {
        printf("Request cancelled.\n");
        return;
    }
    index = choice - 1;

    if (strcmp(mentors[index].userId, currentUser) == 0) {
        printf("Error: you cannot request mentorship from yourself.\n");
        return;
    }
    for (i = 0; i < mentorRequestCount; i++) {
        if (mentorRequests[i].mentorIndex == index &&
            strcmp(mentorRequests[i].juniorId, currentUser) == 0 &&
            mentorRequests[i].status != MENTOR_DECLINED) {
            printf("Error: you already have a %s request with this mentor.\n",
                   mentorStatusText(mentorRequests[i].status));
            return;
        }
    }
    if (mentorRequestCount >= MAX_MENTOR_REQUESTS) {
        printf("Error: mentorship request storage is full.\n");
        return;
    }

    readText("What do you want guidance on? ",
             mentorRequests[mentorRequestCount].topic, QUESTION_SIZE);
    mentorRequests[mentorRequestCount].mentorIndex = index;
    snprintf(mentorRequests[mentorRequestCount].juniorId, TEXT_SIZE, "%s",
             currentUser);
    mentorRequests[mentorRequestCount].status = MENTOR_PENDING;
    mentorRequestCount++;

    printf("Mentorship request sent to %s. Status: Pending.\n",
           mentors[index].name);
}

static void showMyMentorRequests(void)
{
    int i;
    int found = 0;

    for (i = 0; i < mentorRequestCount; i++) {
        if (strcmp(mentorRequests[i].juniorId, currentUser) == 0) {
            if (found == 0) {
                printf("\n%-14s %-10s %s\n", "Mentor", "Status", "Topic");
            }
            printf("%-14s %-10s %s\n",
                   mentors[mentorRequests[i].mentorIndex].name,
                   mentorStatusText(mentorRequests[i].status),
                   mentorRequests[i].topic);
            found++;
        }
    }
    if (found == 0) {
        printf("You have not sent any mentorship requests yet.\n");
    }
}

/* Requests sent to the logged-in user (only if he or she is a mentor). */
static void mentorDesk(void)
{
    int i;
    int mine = 0;
    int choice;
    int action;

    for (i = 0; i < mentorRequestCount; i++) {
        if (strcmp(mentors[mentorRequests[i].mentorIndex].userId,
                   currentUser) == 0) {
            if (mine == 0) {
                printf("\n%-3s %-12s %-10s %s\n", "No", "Junior", "Status", "Topic");
            }
            printf("%-3d %-12s %-10s %s\n", i + 1, mentorRequests[i].juniorId,
                   mentorStatusText(mentorRequests[i].status),
                   mentorRequests[i].topic);
            mine++;
        }
    }
    if (mine == 0) {
        printf("No mentorship requests for you.\n");
        printf("(Only mentors can receive requests. Demo mentors log in as\n");
        printf(" 253-35-082 or 253-35-130.)\n");
        return;
    }

    choice = readNumber("Enter request number to answer (0 to go back): ",
                        0, mentorRequestCount);
    if (choice == 0) {
        return;
    }
    i = choice - 1;
    if (strcmp(mentors[mentorRequests[i].mentorIndex].userId, currentUser) != 0) {
        printf("Error: that request is not addressed to you.\n");
        return;
    }
    if (mentorRequests[i].status != MENTOR_PENDING) {
        printf("Error: this request was already answered.\n");
        return;
    }
    action = readNumber("1. Accept   2. Decline   0. Cancel : ", 0, 2);
    if (action == 1) {
        mentorRequests[i].status = MENTOR_ACCEPTED;
        printf("You are now the mentor of %s.\n", mentorRequests[i].juniorId);
    } else if (action == 2) {
        mentorRequests[i].status = MENTOR_DECLINED;
        printf("Request declined.\n");
    }
}

static void mentorMenu(void)
{
    int choice;

    do {
        printf("\n----- MENTOR CONNECT -----\n");
        printf("1. View mentors\n");
        printf("2. Request mentorship (junior)\n");
        printf("3. My mentorship requests\n");
        printf("4. Mentor desk (requests sent to me)\n");
        printf("0. Back to main menu\n");
        choice = readNumber("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1: showMentors();          break;
            case 2: requestMentorship();    break;
            case 3: showMyMentorRequests(); break;
            case 4: mentorDesk();           break;
            case 0: break;
        }
    } while (choice != 0);
}

/* ======================================================================
   PART 9: Public Functions (declared in academic_pillar.h)
   ====================================================================== */

/* Call once at program start. Safe to call more than once. */
void academic_init(void)
{
    static int initialised = 0;

    if (initialised) {
        return;
    }
    loadSampleData();
    initialised = 1;
}

/* Runs the Academic Pillar menu. Returns when the user chooses 0 (Back). */
int academic_menu(void)
{
    int choice;

    snprintf(currentUser, sizeof(currentUser), "%s", login_current_user());
    academic_init();    /* make sure sample data is loaded */

    do {
        showMainMenu();
        choice = readNumber("Enter your choice: ", 0, 7);

        switch (choice) {
            case 1: findNotesMenu();  break;
            case 2: tutorMenu();      break;
            case 3: equipmentMenu();  break;
            case 4: qnaMenu();        break;
            case 5: showSummary();    break;
            case 6: aiTutorMenu();    break;
            case 7: mentorMenu();     break;
            case 0: printf("\nLeaving Academic Pillar...\n"); break;
            default: printf("Invalid choice.\n"); break;
        }
    } while (choice != 0);

    return 1;  /* Back to the Main Dashboard */
}

/* Prints the academic summary only (handy for a combined dashboard). */
void academic_show_summary(void)
{
    showSummary();
}
