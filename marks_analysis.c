/*
 * Student Marks Analysis System using Arrays
 * 26GE005 Problem Solving Using C - Mini Project (Team 02, CSE)
 *
 * Team   : Haripriya K (7376261CS202)
 *          Harshidha B (7376261CS207)
 *          Janavarshini S (7376261CS220)
 * Mentor : Sangeetha S N
 *
 * Concepts : 1D and 2D arrays, character arrays, string functions,
 *            decision making, loops, break/continue, type conversion
 */
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 60     /* size of one class               */
#define SUBJECTS     5      /* number of subjects              */
#define NAME_LEN     30     /* longest name + '\0'             */
#define REG_LEN      15     /* longest register number + '\0'  */
#define LINE_LEN     100    /* buffer for one line of input    */
#define PASS_MARK    50     /* minimum mark in each subject    */

/* Subject names: a 2D character array (one string per row) */
const char subject[SUBJECTS][15] = {
    "Maths", "Physics", "Chemistry", "English", "C Programming"
};

/* Parallel arrays: the same index refers to the same student */
char regNo[MAX_STUDENTS][REG_LEN];
char name[MAX_STUDENTS][NAME_LEN];
int  marks[MAX_STUDENTS][SUBJECTS];
int  total[MAX_STUDENTS];
float average[MAX_STUDENTS];
int  count = 0;             /* number of students entered      */

/* ---------- function prototypes ---------- */
int  readLine(const char prompt[], char line[]);
void readText(const char prompt[], char text[], int size);
int  readNumber(const char prompt[], int low, int high);
int  findByRegNo(const char key[]);
int  isPass(int i);
const char *gradeOf(int i);
void addStudent(void);
void printHeading(void);
void printRow(int i);
void displayAll(void);
void searchStudent(void);
void subjectAnalysis(void);
void rankList(void);

/* Prints the prompt and reads one line. Returns 0 if input has ended. */
int readLine(const char prompt[], char line[])
{
    int ch;

    printf("%s", prompt);
    if (fgets(line, LINE_LEN, stdin) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL) {        /* line was too long:    */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;                                /* throw away the rest   */
    }
    line[strcspn(line, "\n")] = '\0';          /* remove the Enter key */
    return 1;
}

/* Reads text (spaces allowed). Repeats if it is empty or too long. */
void readText(const char prompt[], char text[], int size)
{
    char line[LINE_LEN];

    while (1) {
        if (!readLine(prompt, line)) {       /* input closed */
            text[0] = '\0';
            return;
        }

        if (strlen(line) == 0)
            printf("  Error: this cannot be empty.\n");
        else if (strlen(line) >= (size_t)size)
            printf("  Error: use at most %d characters.\n", size - 1);
        else {
            strcpy(text, line);
            return;
        }
    }
}

/* Reads a whole number between low and high. Returns low-1 if input ends. */
int readNumber(const char prompt[], int low, int high)
{
    char line[LINE_LEN];
    int value;
    char extra;

    while (1) {
        if (!readLine(prompt, line))
            return low - 1;

        /* exactly one item must be converted: a number and nothing else */
        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= low && value <= high)
            return value;

        printf("  Error: enter a number from %d to %d.\n", low, high);
    }
}

/* Returns the index of the student, or -1 if not found */
int findByRegNo(const char key[])
{
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(regNo[i], key) == 0)
            return i;
    }
    return -1;
}

/* Returns 1 if the student passed every subject, otherwise 0 */
int isPass(int i)
{
    int j;

    for (j = 0; j < SUBJECTS; j++) {
        if (marks[i][j] < PASS_MARK)
            return 0;
    }
    return 1;
}

/* Grade from the average; RA means re-appear */
const char *gradeOf(int i)
{
    if (!isPass(i))
        return "RA";
    else if (average[i] >= 91)
        return "O";
    else if (average[i] >= 81)
        return "A+";
    else if (average[i] >= 71)
        return "A";
    else if (average[i] >= 61)
        return "B+";
    else if (average[i] >= 56)
        return "B";
    else
        return "C";
}

/* Reads one student's details and marks, then finds total and average */
void addStudent(void)
{
    char reg[REG_LEN];
    char prompt[LINE_LEN];
    int j, mark;

    if (count == MAX_STUDENTS) {
        printf("The list is full.\n");
        return;
    }

    readText("Register number : ", reg, REG_LEN);
    if (strlen(reg) == 0)
        return;
    if (findByRegNo(reg) != -1) {
        printf("  Error: %s already exists.\n", reg);
        return;
    }
    strcpy(regNo[count], reg);
    readText("Name            : ", name[count], NAME_LEN);

    total[count] = 0;
    for (j = 0; j < SUBJECTS; j++) {
        sprintf(prompt, "%-16s: ", subject[j]);
        mark = readNumber(prompt, 0, 100);
        if (mark < 0)           /* input closed: do not save */
            return;
        marks[count][j] = mark;
        total[count] += mark;
    }

    /* type conversion: without (float) the decimals would be lost */
    average[count] = (float)total[count] / SUBJECTS;
    count++;
    printf("Student added successfully.\n");
}

void printHeading(void)
{
    printf("\n%-13s %-16s %4s %4s %4s %4s %4s %5s %6s %-6s %s\n",
           "Reg. No", "Name", "MAT", "PHY", "CHE", "ENG", "C",
           "Total", "Avg", "Result", "Grade");
    printf("------------------------------------------------------------------------------\n");
}

void printRow(int i)
{
    int j;

    printf("%-13s %-16.16s", regNo[i], name[i]);
    for (j = 0; j < SUBJECTS; j++)
        printf(" %4d", marks[i][j]);
    printf(" %5d %6.2f %-6s %s\n", total[i], average[i],
           isPass(i) ? "PASS" : "FAIL", gradeOf(i));
}

void displayAll(void)
{
    int i;

    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    printHeading();
    for (i = 0; i < count; i++)
        printRow(i);
    printf("Total students: %d\n", count);
}

void searchStudent(void)
{
    char key[REG_LEN];
    int i;

    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    readText("Register number to search: ", key, REG_LEN);
    i = findByRegNo(key);
    if (i == -1) {
        printf("Student %s not found.\n", key);
        return;
    }
    printHeading();
    printRow(i);
}

/* For each subject: average, highest, lowest and number passed */
void subjectAnalysis(void)
{
    int i, j, sum, high, low, passed, classPassed = 0, top = 0;

    if (count == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\n%-16s %8s %8s %7s %7s\n",
           "Subject", "Average", "Highest", "Lowest", "Passed");
    printf("--------------------------------------------------\n");
    for (j = 0; j < SUBJECTS; j++) {        /* outer loop: subjects */
        sum = 0;
        passed = 0;
        high = marks[0][j];
        low = marks[0][j];
        for (i = 0; i < count; i++) {       /* inner loop: students */
            sum += marks[i][j];
            if (marks[i][j] > high)
                high = marks[i][j];
            if (marks[i][j] < low)
                low = marks[i][j];
            if (marks[i][j] >= PASS_MARK)
                passed++;
        }
        printf("%-16s %8.2f %8d %7d %7d\n",
               subject[j], (float)sum / count, high, low, passed);
    }

    for (i = 0; i < count; i++) {
        if (isPass(i))
            classPassed++;
        if (total[i] > total[top])
            top = i;
    }
    printf("\nClass pass percentage : %.2f%%\n",
           100.0f * classPassed / count);
    printf("Highest total         : %d (%s)\n", total[top], name[top]);
}

/* Ranks the passed students by total. Equal totals get the same rank. */
void rankList(void)
{
    int order[MAX_STUDENTS];    /* student indexes, to be sorted */
    int n = 0, i, j, temp, rank = 0;

    for (i = 0; i < count; i++) {
        if (!isPass(i))
            continue;           /* failed students are not ranked */
        order[n] = i;
        n++;
    }
    if (n == 0) {
        printf("No passed students to rank.\n");
        return;
    }

    /* bubble sort, highest total first; the records do not move */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (total[order[j]] < total[order[j + 1]]) {
                temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    printf("\n%-5s %-13s %-20s %5s %6s\n",
           "Rank", "Reg. No", "Name", "Total", "Avg");
    printf("----------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        if (i == 0 || total[order[i]] < total[order[i - 1]])
            rank = i + 1;
        printf("%-5d %-13s %-20.20s %5d %6.2f\n", rank, regNo[order[i]],
               name[order[i]], total[order[i]], average[order[i]]);
    }
}

int main(void)
{
    int choice;

    do {
        printf("\n===== STUDENT MARKS ANALYSIS SYSTEM =====\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student\n");
        printf("4. Subject-wise analysis\n");
        printf("5. Rank list\n");
        printf("6. Exit\n");

        choice = readNumber("Enter your choice: ", 1, 6);
        if (choice < 1)         /* input closed */
            break;

        switch (choice) {
        case 1: addStudent();      break;
        case 2: displayAll();      break;
        case 3: searchStudent();   break;
        case 4: subjectAnalysis(); break;
        case 5: rankList();        break;
        case 6: printf("Thank you.\n"); break;
        }
    } while (choice != 6);

    return 0;
}
