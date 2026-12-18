#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DEPARTMENT_COUNT   4
#define FACULTY_COUNT      8
#define MAX_INPUT          100
#define MAX_MESSAGE        200

/* Set to 1 when the input stream ends (for example Ctrl+D / Ctrl+Z). */
static int inputEnded = 0;
struct Faculty
{
    int  id;
    char name[40];
    char department[10];
    char designation[30];
    char email[50];
    char room[30];
    char officeHours[60];
};

/* Department codes and full names (same position = same department) */
static char departmentCodes[DEPARTMENT_COUNT][10] = {"SWE", "CSE", "Civil", "Law"};
static char departmentNames[DEPARTMENT_COUNT][40] =
{
    "Software Engineering",
    "Computer Science and Engineering",
    "Civil Engineering",
    "Law"
};
/* SAMPLE FACULTY DATA (fictional - not real university staff) */
static struct Faculty facultyList[FACULTY_COUNT] =
{
    {101, "Dr. Nadia Karim",      "SWE",   "Professor",           "nadia.karim@sample-unihub.edu",
          "Room 401, Building A", "Sun and Tue, 10:00 AM - 12:00 PM"},
    {102, "Mr. Imran Hossain",    "SWE",   "Lecturer",            "imran.hossain@sample-unihub.edu",
          "Room 405, Building A", "Mon and Wed, 2:00 PM - 4:00 PM"},
    {201, "Dr. Farhan Chowdhury", "CSE",   "Associate Professor", "farhan.chowdhury@sample-unihub.edu",
          "Room 302, Building B", "Sun and Thu, 11:00 AM - 1:00 PM"},
    {202, "Ms. Tasnia Akter",     "CSE",   "Assistant Professor", "tasnia.akter@sample-unihub.edu",
          "Room 308, Building B", "Tue and Wed, 1:00 PM - 3:00 PM"},
    {301, "Dr. Rafiq Mahmud",     "Civil", "Professor",           "rafiq.mahmud@sample-unihub.edu",
          "Room 210, Building C", "Mon and Thu, 9:00 AM - 11:00 AM"},
    {302, "Ms. Sabrina Sultana",  "Civil", "Lecturer",            "sabrina.sultana@sample-unihub.edu",
          "Room 214, Building C", "Sun and Wed, 12:00 PM - 2:00 PM"},
    {401, "Dr. Kamal Uddin",      "Law",   "Professor",           "kamal.uddin@sample-unihub.edu",
          "Room 105, Building D", "Tue and Thu, 10:00 AM - 12:00 PM"},
    {402, "Ms. Mehnaz Rahim",     "Law",   "Senior Lecturer",     "mehnaz.rahim@sample-unihub.edu",
          "Room 108, Building D", "Mon and Wed, 11:00 AM - 1:00 PM"}
};
/* Reads one full line of text (spaces allowed) and removes the Enter key.
   If the user types more than the array can hold, the extra is discarded. */
static void readLine(char text[], int size)
{
    int length;
    int ch;

    if (fgets(text, size, stdin) == NULL)
    {
        text[0] = '\0';
        inputEnded = 1;
        return;
    }

    length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else
    {
        /* line was too long: throw away the leftover characters */
        ch = getchar();
        while (ch != '\n' && ch != EOF)
        {
            ch = getchar();
        }
    }
}


static int readNumber(void)
{
    char line[MAX_INPUT];
    int number;
    char extra;

    readLine(line, MAX_INPUT);

    if (inputEnded)
    {
        return -2;
    }

    if (strlen(line) > 9)
    {
        return -1;
    }


    if (sscanf(line, "%d %c", &number, &extra) == 1)
    {
        return number;
    }

    return -1;
}
static void displayDepartments(void)
{
    int i;

    printf("\n--- Departments ---\n");
    for (i = 0; i < DEPARTMENT_COUNT; i++)
    {
        printf("%d. %-6s - %s\n", i + 1, departmentCodes[i], departmentNames[i]);
    }
}


static int selectDepartment(void)
{
    int choice;

    displayDepartments();
    printf("Enter department number (1-%d): ", DEPARTMENT_COUNT);
    choice = readNumber();

    if (choice < 1 || choice > DEPARTMENT_COUNT)
    {
        printf("Error: invalid department choice.\n");
        return -1;
    }

    printf("Department selected: %s - %s\n",
           departmentCodes[choice - 1], departmentNames[choice - 1]);
    return choice - 1;
}


static int displayFacultyDirectory(int departmentIndex)
{
    int i;
    int count = 0;

    printf("\n--- Faculty Directory: %s (SAMPLE DATA - fictional) ---\n",
           departmentCodes[departmentIndex]);
    printf("%-5s %-22s %-20s %s\n", "ID", "Name", "Designation", "Email");

    for (i = 0; i < FACULTY_COUNT; i++)
    {
        if (strcmp(facultyList[i].department, departmentCodes[departmentIndex]) == 0)
        {
            printf("%-5d %-22s %-20s %s\n",
                   facultyList[i].id,
                   facultyList[i].name,
                   facultyList[i].designation,
                   facultyList[i].email);
            count++;
        }
    }

    if (count == 0)
    {
        printf("No faculty found for this department.\n");
    }

    return count;
}


static void displayFacultyProfile(int facultyIndex)
{
    printf("\n========= FACULTY PROFILE (SAMPLE DATA - fictional) =========\n");
    printf("Faculty ID   : %d\n", facultyList[facultyIndex].id);
    printf("Name         : %s\n", facultyList[facultyIndex].name);
    printf("Department   : %s\n", facultyList[facultyIndex].department);
    printf("Designation  : %s\n", facultyList[facultyIndex].designation);
    printf("Email        : %s\n", facultyList[facultyIndex].email);
    printf("Office Room  : %s\n", facultyList[facultyIndex].room);
    printf("Office Hours : %s\n", facultyList[facultyIndex].officeHours);
    printf("==============================================================\n");
}


static int chooseFaculty(int departmentIndex)
{
    int count;
    int enteredId;
    int i;

    count = displayFacultyDirectory(departmentIndex);
    if (count == 0)
    {
        return -1;
    }

    printf("Enter the Faculty ID: ");
    enteredId = readNumber();

    for (i = 0; i < FACULTY_COUNT; i++)
    {
        if (facultyList[i].id == enteredId &&
            strcmp(facultyList[i].department, departmentCodes[departmentIndex]) == 0)
        {
            return i;
        }
    }

    printf("Error: invalid Faculty ID for the selected department.\n");
    return -1;
}


static void sendDirectMessage(int facultyIndex, char senderId[])
{
    char message[MAX_MESSAGE];

    printf("\n--- Direct Message ---\n");
    printf("To: %s (%s)\n", facultyList[facultyIndex].name,
           facultyList[facultyIndex].email);
    printf("Type your short message (max %d characters), then press Enter:\n> ",
           MAX_MESSAGE - 1);
    readLine(message, MAX_MESSAGE);

    if (strlen(message) == 0)
    {
        printf("Error: the message is empty. Nothing was sent.\n");
        return;
    }

    printf("\n===== MESSAGE SUBMITTED (CONSOLE DEMONSTRATION) =====\n");
    printf("From    : Student %s\n", senderId);
    printf("To      : %s (ID %d)\n", facultyList[facultyIndex].name,
           facultyList[facultyIndex].id);
    printf("Message : %s\n", message);
    printf("Note    : This is a demo. No real message was delivered.\n");
    printf("=====================================================\n");
}


static void showMainMenu(int selectedDepartment)
{
    printf("\n=========== UNI-HUB EXPERT HUB ===========\n");
    if (selectedDepartment == -1)
    {
        printf("Current department: (none selected)\n");
    }
    else
    {
        printf("Current department: %s\n", departmentCodes[selectedDepartment]);
    }
    printf("1. View Departments\n");
    printf("2. Select a Department\n");
    printf("3. View Faculty Directory\n");
    printf("4. View Faculty Details and Office Hours\n");
    printf("5. Send a Direct Message to a Faculty Member\n");
    printf("6. Support System (skills, problem search, legal help)\n");
    printf("7. Back to Main Dashboard\n");
}


static void handleFacultyDetails(int selectedDepartment, char studentId[])
{
    int facultyIndex;
    int answer;

    if (selectedDepartment == -1)
    {
        printf("Please select a department first (menu option 2).\n");
        return;
    }

    facultyIndex = chooseFaculty(selectedDepartment);
    if (facultyIndex == -1)
    {
        return;
    }

    displayFacultyProfile(facultyIndex);
    printf("Send a direct message to this faculty member? (1 = Yes, 0 = No): ");
    answer = readNumber();

    if (answer == 1)
    {
        sendDirectMessage(facultyIndex, studentId);
    }
}


static void handleSendMessage(int selectedDepartment, char studentId[])
{
    int facultyIndex;

    if (selectedDepartment == -1)
    {
        printf("Please select a department first (menu option 2).\n");
        return;
    }

    facultyIndex = chooseFaculty(selectedDepartment);
    if (facultyIndex == -1)
    {
        return;
    }

    sendDirectMessage(facultyIndex, studentId);
}


/* ======================================================================
   SUPPORT SYSTEM
   Share skills -> Search a problem -> Legal Support -> Legal Expert Hub
   -> suggestion, help and ways to reduce the problem -> appointment.
   All data is SAMPLE / DEMO data kept in memory. The legal text is
   general information only, NOT real legal advice.
   ====================================================================== */
#define MAX_SKILLS            30
#define MAX_APPOINTMENTS      30
#define LEGAL_CATEGORY_COUNT  4
#define LEGAL_EXPERT_COUNT    3

struct SkillPost
{
    char ownerId[40];
    char skill[50];
    char description[100];
};

struct LegalCategory
{
    char name[50];
    char keywords[120];      /* words used by "Search a Problem" */
    char suggestion[160];
    char help[160];
    char steps[4][100];      /* ways to reduce / mitigate the problem */
};

struct LegalExpert
{
    char name[40];
    char title[40];
    char specialty[80];
    char availability[60];
};

struct Appointment
{
    char studentId[40];
    int  expert;
    int  category;
    char problem[MAX_MESSAGE];
    char preferredTime[40];
};

/* SAMPLE skills (fictional). Students add their own with option 1. */
static struct SkillPost skillPosts[MAX_SKILLS] =
{
    {"Sample Student A", "Python programming",
     "Can help debug beginner Python and C assignments."},
    {"Sample Student B", "Graphic design",
     "Can help with posters, logos and presentation slides."},
    {"Sample Student C", "Calculus and math",
     "Can explain limits, derivatives and exam problems."}
};
static int skillCount = 3;

static struct LegalCategory legalCategories[LEGAL_CATEGORY_COUNT] =
{
    {
        "Harassment, ragging or bullying",
        "harass ragging bully threat stalk abuse molest",
        "Do not face this alone. Move to a safe place and tell a trusted person.",
        "A legal expert can explain your rights and help you write a complaint.",
        {
            "Write down dates, places, names and exactly what happened.",
            "Save messages, photos or witness names as evidence.",
            "Report in writing to the proctor or anti-harassment committee.",
            "Book a legal expert appointment to plan the complaint."
        }
    },
    {
        "Cyber crime or online abuse",
        "cyber hack online blackmail fake account leak scam phish password",
        "Act quickly: secure your accounts and keep proof before anything is deleted.",
        "A legal expert can guide you on reporting to the police cyber unit.",
        {
            "Take screenshots showing the date, link and username.",
            "Change your passwords and turn on two-step login.",
            "Report the account or post to the platform.",
            "Book a legal expert appointment and report to the police."
        }
    },
    {
        "Rental, hostel or contract dispute",
        "rent hostel landlord contract deposit lease agreement evict mess",
        "Check what was agreed in writing before arguing about it.",
        "A legal expert can review your agreement and suggest a fair solution.",
        {
            "Collect the signed agreement and all payment receipts.",
            "List what was promised and what went wrong, with dates.",
            "Send a polite written notice to the other side.",
            "Ask a legal expert to review the papers before you sign again."
        }
    },
    {
        "Academic dispute (plagiarism, grade appeal)",
        "plagiar cheat grade marks appeal exam result accus dismiss",
        "Stay calm and follow the official appeal process before the deadline.",
        "A legal expert can help you prepare your case for the hearing.",
        {
            "Read the university academic integrity and exam rules.",
            "Collect your answer scripts, drafts and emails as proof.",
            "Submit a formal written appeal before the deadline.",
            "Prepare with a legal expert before the hearing."
        }
    }
};

/* SAMPLE legal experts (fictional - not real people). */
static struct LegalExpert legalExperts[LEGAL_EXPERT_COUNT] =
{
    {"Dr. Kamal Uddin",     "Professor of Law",
     "Student rights, academic disputes, contracts",
     "Tue and Thu, 10:00 AM - 12:00 PM"},
    {"Ms. Mehnaz Rahim",    "Senior Lecturer, Law",
     "Cyber law, harassment, contracts",
     "Mon and Wed, 11:00 AM - 1:00 PM"},
    {"Adv. Sharmin Jahan",  "Visiting Advocate, Legal Aid Cell",
     "Harassment, hostel and rental disputes",
     "Sat, 3:00 PM - 5:00 PM"}
};

static struct Appointment appointments[MAX_APPOINTMENTS];
static int appointmentCount = 0;

/* Reads a required text. Returns 1 if text was typed, 0 if the input
   ended or the text was empty (an error message is printed). */
static int askText(const char prompt[], char text[], int size)
{
    printf("%s", prompt);
    readLine(text, size);

    if (inputEnded)
    {
        return 0;
    }
    if (strlen(text) == 0)
    {
        printf("Error: this field cannot be empty. Please try again later.\n");
        return 0;
    }
    return 1;
}

static void toLowerText(const char source[], char result[], int size)
{
    int i = 0;

    while (source[i] != '\0' && i < size - 1)
    {
        result[i] = (char)tolower((unsigned char)source[i]);
        i++;
    }
    result[i] = '\0';
}

/* Counts how many useful words of 'words' (separated by spaces or
   punctuation) appear inside 'haystack'. Both must be lower case. */
static int countMatches(const char haystack[], const char words[])
{
    static const char *ignored[] = {"with", "have", "that", "this", "from",
                                    "need", "help", "about", "what", "your",
                                    "into", "some", "and", "the", "for"};
    char copy[256];
    char *token;
    int count = 0;
    int i;
    int skip;

    snprintf(copy, sizeof(copy), "%s", words);
    token = strtok(copy, " ,.;:!?\t");
    while (token != NULL)
    {
        skip = (strlen(token) < 3);
        for (i = 0; i < (int)(sizeof(ignored) / sizeof(ignored[0])); i++)
        {
            if (strcmp(token, ignored[i]) == 0)
            {
                skip = 1;
            }
        }
        if (!skip && strstr(haystack, token) != NULL)
        {
            count++;
        }
        token = strtok(NULL, " ,.;:!?\t");
    }
    return count;
}

static void shareSkill(const char studentId[])
{
    struct SkillPost *post;

    if (skillCount >= MAX_SKILLS)
    {
        printf("Error: skill storage is full (maximum %d).\n", MAX_SKILLS);
        return;
    }

    post = &skillPosts[skillCount];
    printf("\n--- Share Your Skill ---\n");
    if (!askText("Skill name (example: Python programming): ",
                 post->skill, (int)sizeof(post->skill)))
    {
        return;
    }
    if (!askText("How can you help others with it? ",
                 post->description, (int)sizeof(post->description)))
    {
        return;
    }

    snprintf(post->ownerId, sizeof(post->ownerId), "%s", studentId);
    skillCount++;
    printf("Thank you! Your skill \"%s\" is now shared with other students.\n",
           post->skill);
}

static void viewSkills(void)
{
    int i;

    printf("\n--- Shared Skills ---\n");
    if (skillCount == 0)
    {
        printf("No skills have been shared yet.\n");
        return;
    }
    printf("%-3s %-18s %-26s %s\n", "No", "Shared by", "Skill", "How they can help");
    for (i = 0; i < skillCount; i++)
    {
        printf("%-3d %-18s %-26s %s\n", i + 1, skillPosts[i].ownerId,
               skillPosts[i].skill, skillPosts[i].description);
    }
}

static void showLegalCategories(void)
{
    int i;

    printf("\n--- Legal Support Topics ---\n");
    for (i = 0; i < LEGAL_CATEGORY_COUNT; i++)
    {
        printf("%d. %s\n", i + 1, legalCategories[i].name);
    }
}

/* Shows the suggestion, the help available and the steps to reduce the
   problem for one legal topic. */
static void showLegalGuidance(int category)
{
    int i;

    printf("\n========= LEGAL SUPPORT: %s =========\n", legalCategories[category].name);
    printf("Suggestion : %s\n", legalCategories[category].suggestion);
    printf("How we help: %s\n", legalCategories[category].help);
    printf("\nSteps to reduce the problem:\n");
    for (i = 0; i < 4; i++)
    {
        printf("  %d. %s\n", i + 1, legalCategories[category].steps[i]);
    }
    printf("\nNote: general information only, not real legal advice.\n");
    printf("In immediate danger? Use the Emergency Pillar or call 999.\n");
    printf("=============================================================\n");
}

static int chooseLegalExpert(void)
{
    int i;
    int choice;

    printf("\n--- Legal Expert Hub (SAMPLE DATA - fictional) ---\n");
    for (i = 0; i < LEGAL_EXPERT_COUNT; i++)
    {
        printf("%d. %s - %s\n", i + 1, legalExperts[i].name, legalExperts[i].title);
        printf("   Specialty    : %s\n", legalExperts[i].specialty);
        printf("   Available    : %s\n", legalExperts[i].availability);
    }
    printf("Choose an expert (1-%d): ", LEGAL_EXPERT_COUNT);
    choice = readNumber();

    if (choice < 1 || choice > LEGAL_EXPERT_COUNT)
    {
        printf("Error: invalid expert choice.\n");
        return -1;
    }
    return choice - 1;
}

static void bookAppointment(int category, const char studentId[])
{
    struct Appointment *appt;
    int expert;

    if (appointmentCount >= MAX_APPOINTMENTS)
    {
        printf("Error: appointment storage is full.\n");
        return;
    }

    expert = chooseLegalExpert();
    if (expert == -1)
    {
        return;
    }

    appt = &appointments[appointmentCount];
    if (!askText("Briefly describe your problem: ", appt->problem, MAX_MESSAGE))
    {
        return;
    }
    if (!askText("Preferred day and time (example: Tue 11 AM): ",
                 appt->preferredTime, (int)sizeof(appt->preferredTime)))
    {
        return;
    }

    snprintf(appt->studentId, sizeof(appt->studentId), "%s", studentId);
    appt->expert = expert;
    appt->category = category;
    appointmentCount++;

    printf("\n===== APPOINTMENT REQUEST SUBMITTED (CONSOLE DEMONSTRATION) =====\n");
    printf("Reference : LA-%03d\n", appointmentCount);
    printf("Student   : %s\n", appt->studentId);
    printf("Expert    : %s\n", legalExperts[expert].name);
    printf("Topic     : %s\n", legalCategories[category].name);
    printf("Time      : %s\n", appt->preferredTime);
    printf("Problem   : %s\n", appt->problem);
    printf("Note      : This is a demo. No real appointment was made.\n");
    printf("=================================================================\n");
}

/* Guidance for one topic, then an optional appointment. */
static void legalSupportForCategory(int category, const char studentId[])
{
    int answer;

    showLegalGuidance(category);
    printf("Book an appointment with a legal expert? (1 = Yes, 0 = No): ");
    answer = readNumber();
    if (answer == 1)
    {
        bookAppointment(category, studentId);
    }
}

static void legalSupportMenu(const char studentId[])
{
    int choice;

    showLegalCategories();
    printf("Choose a topic (1-%d): ", LEGAL_CATEGORY_COUNT);
    choice = readNumber();

    if (choice < 1 || choice > LEGAL_CATEGORY_COUNT)
    {
        printf("Error: invalid topic choice.\n");
        return;
    }
    legalSupportForCategory(choice - 1, studentId);
}

static void viewMyAppointments(const char studentId[])
{
    int i;
    int found = 0;

    printf("\n--- My Legal Appointments ---\n");
    for (i = 0; i < appointmentCount; i++)
    {
        if (strcmp(appointments[i].studentId, studentId) == 0)
        {
            printf("LA-%03d | %s | %s | %s | Status: Requested\n", i + 1,
                   legalExperts[appointments[i].expert].name,
                   legalCategories[appointments[i].category].name,
                   appointments[i].preferredTime);
            found++;
        }
    }
    if (found == 0)
    {
        printf("You have no appointment requests yet.\n");
    }
}

/* Search a problem: finds students who shared a matching skill and the
   legal topics that match, then offers legal support. */
static void searchProblem(const char studentId[])
{
    char problem[MAX_MESSAGE];
    char query[MAX_MESSAGE];
    char text[160];
    char lowerText[160];
    int i;
    int score;
    int skillHits = 0;
    int bestCategory = -1;
    int bestScore = 0;
    int answer;

    printf("\n--- Search a Problem ---\n");
    printf("Describe your problem in a few words\n");
    printf("(examples: python error, ragging, hostel deposit, fake account)\n");
    if (!askText("> ", problem, MAX_MESSAGE))
    {
        return;
    }
    toLowerText(problem, query, (int)sizeof(query));

    printf("\nStudents who can help (shared skills):\n");
    for (i = 0; i < skillCount; i++)
    {
        snprintf(text, sizeof(text), "%s %s", skillPosts[i].skill,
                 skillPosts[i].description);
        toLowerText(text, lowerText, (int)sizeof(lowerText));
        if (countMatches(lowerText, query) > 0)
        {
            printf("  - %s: %s (%s)\n", skillPosts[i].ownerId,
                   skillPosts[i].skill, skillPosts[i].description);
            skillHits++;
        }
    }
    if (skillHits == 0)
    {
        printf("  No matching shared skill found.\n");
    }

    for (i = 0; i < LEGAL_CATEGORY_COUNT; i++)
    {
        score = countMatches(query, legalCategories[i].keywords);
        if (score > bestScore)
        {
            bestScore = score;
            bestCategory = i;
        }
    }

    if (bestCategory == -1)
    {
        printf("\nNo legal topic matched. You can still open Legal Support from the menu.\n");
        return;
    }

    printf("\nThis looks like a legal problem: %s\n", legalCategories[bestCategory].name);
    printf("Open Legal Support for this topic? (1 = Yes, 0 = No): ");
    answer = readNumber();
    if (answer == 1)
    {
        legalSupportForCategory(bestCategory, studentId);
    }
}

static void supportSystemMenu(const char studentId[])
{
    int choice = -1;

    while (choice != 0)
    {
        printf("\n=========== SUPPORT SYSTEM ===========\n");
        printf("1. Share My Skill\n");
        printf("2. View Shared Skills\n");
        printf("3. Search a Problem\n");
        printf("4. Legal Support (Legal Expert Hub)\n");
        printf("5. My Legal Appointments\n");
        printf("0. Back to Expert Hub\n");
        printf("Enter your choice (0-5): ");
        choice = readNumber();

        switch (choice)
        {
            case -2: return;
            case 1: shareSkill(studentId); break;
            case 2: viewSkills(); break;
            case 3: searchProblem(studentId); break;
            case 4: legalSupportMenu(studentId); break;
            case 5: viewMyAppointments(studentId); break;
            case 0: break;
            default: printf("Error: invalid menu choice. Please enter 0 to 5.\n");
        }
    }
}

/* Public entry point. Authentication is handled by the central Uni-Hub login. */
int expert_hub_menu(const char *logged_in_id)
{
    int selectedDepartment = -1;
    int menuChoice = 0;
    int newDepartment;
    char studentId[40];
    snprintf(studentId, sizeof(studentId), "%s",
             logged_in_id != NULL ? logged_in_id : "Unknown");

    while (menuChoice != 7) {
        showMainMenu(selectedDepartment);
        printf("Enter your choice (1-7): ");
        menuChoice = readNumber();
        switch (menuChoice) {
            case 1: displayDepartments(); break;
            case 2:
                newDepartment = selectDepartment();
                if (newDepartment != -1) selectedDepartment = newDepartment;
                break;
            case 3:
                if (selectedDepartment == -1)
                    printf("Please select a department first (menu option 2).\n");
                else displayFacultyDirectory(selectedDepartment);
                break;
            case 4: handleFacultyDetails(selectedDepartment, studentId); break;
            case 5: handleSendMessage(selectedDepartment, studentId); break;
            case 6: supportSystemMenu(studentId); break;
            case 7: printf("\nReturning to Main Dashboard...\n"); return 1;
            case -2: return 0;
            default: printf("Error: invalid menu choice. Please enter 1 to 7.\n");
        }
    }
    return 1;
}
