// ============================================================
//         STUDENT MANAGEMENT SYSTEM
//         Features: Add, Search, Display, Delete, Update
//         Storage : student.csv
// ============================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Struct --------------------------------------------------
struct Student {
    int  id;
    char name[30];
    int  age;
    char major[20];
    char section[4];
};

// --- Function Declarations -----------------------------------
void Add(void);
void Search(void);
void Display(void);
void Delete(void);
void Update(void);
void Exit(void);
void toLower(char *str);
void clearInput(void);
void printLine(void);

// --- File Name -----------------------------------------------
#define FILE_NAME "student.csv"

// ============================================================
//  MAIN
// ============================================================
int main() {
    int choice;

    while (1) {
        printf("\n");
        printLine();
        printf("       STUDENT MANAGEMENT SYSTEM\n");
        printLine();
        printf("  [1] Add Student\n");
        printf("  [2] Search Student\n");
        printf("  [3] Display All Students\n");
        printf("  [4] Delete Student\n");
        printf("  [5] Update Student\n");
        printf("  [0] Exit\n");
        printLine();
        printf("  Choose: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf(" Invalid input. Enter a number.\n");
            continue;
        }
        clearInput(); // clear leftover newline

        switch (choice) {
            case 1: Add();     break;
            case 2: Search();  break;
            case 3: Display(); break;
            case 4: Delete();  break;
            case 5: Update();  break;
            case 0: Exit();    return 0;
            default: printf(" Invalid choice. Try again.\n");
        }
    }

    return 0;
}

// ============================================================
//  HELPER FUNCTIONS
// ============================================================

// Print a divider line
void printLine() {
    printf("  ==========================================\n");
}

// Clear leftover characters in input buffer
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Convert string to lowercase safely
void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// ============================================================
//  ADD STUDENT
// ============================================================
void Add() {
    struct Student s;

    printf("\n  --- Add New Student ---\n");

    // ID
    printf("  Enter Student ID   : ");
    if (scanf("%d", &s.id) != 1) {
        clearInput();
        printf(" Invalid ID.\n");
        return;
    }
    clearInput();

    // Check if ID already exists
    FILE *check = fopen(FILE_NAME, "r");
    if (check != NULL) {
        char line[100];
        while (fgets(line, sizeof(line), check)) {
            int existingID = atoi(strtok(line, ","));
            if (existingID == s.id) {
                fclose(check);
                printf(" Student with ID %d already exists!\n", s.id);
                return;
            }
        }
        fclose(check);
    }

    // Name
    printf("  Enter Student Name : ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;
    if (s.name[0] == '\0') {
        printf(" Name cannot be empty.\n");
        return;
    }

    // Age
    printf("  Enter Student Age  : ");
    if (scanf("%d", &s.age) != 1 || s.age <= 0 || s.age > 100) {
        clearInput();
        printf(" Invalid age.\n");
        return;
    }
    clearInput();

    // Major
    printf("  Enter Major        : ");
    fgets(s.major, sizeof(s.major), stdin);
    s.major[strcspn(s.major, "\n")] = 0;
    if (s.major[0] == '\0') {
        printf(" Major cannot be empty.\n");
        return;
    }

    // Section
    printf("  Enter Section      : ");
    fgets(s.section, sizeof(s.section), stdin);
    s.section[strcspn(s.section, "\n")] = 0;
    if (s.section[0] == '\0') {
        printf("  Section cannot be empty.\n");
        return;
    }

    // Save to file
    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        printf(" Error opening file!\n");
        return;
    }
    fprintf(file, "%d,%s,%d,%s,%s\n",
            s.id, s.name, s.age, s.major, s.section);
    fclose(file);

    printf(" Student added successfully!\n");
}

// ============================================================
//  SEARCH STUDENT
// ============================================================
void Search() {
    char input[30];

    printf("\n  --- Search Student ---\n");
    printf("  Enter ID or Name   : ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    // Empty check
    if (input[0] == '\0') {
        printf(" No input entered.\n");
        return;
    }

    // Check if number or name
    int isNumber = 1;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit((unsigned char)input[i])) {
            isNumber = 0;
            break;
        }
    }

    int searchID = isNumber ? atoi(input) : 0;

    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf(" No student data found!\n");
        return;
    }

    char line[100];
    int  found = 0;

    while (fgets(line, sizeof(line), file)) {
        char temp[100];
        strncpy(temp, line, sizeof(temp) - 1);
        temp[sizeof(temp) - 1] = '\0';

        char *idStr   = strtok(temp,  ",");
        char *name    = strtok(NULL, ",");
        char *ageStr  = strtok(NULL, ",");
        char *major   = strtok(NULL, ",");
        char *section = strtok(NULL, "\n");

        if (!idStr || !name || !ageStr || !major || !section)
            continue;

        int matched = 0;

        if (isNumber) {
            if (atoi(idStr) == searchID)
                matched = 1;
        } else {
            // Case-insensitive name compare
            char inputLower[30], nameLower[30];
            strncpy(inputLower, input, sizeof(inputLower) - 1);
            inputLower[sizeof(inputLower) - 1] = '\0';
            strncpy(nameLower, name, sizeof(nameLower) - 1);
            nameLower[sizeof(nameLower) - 1] = '\0';
            toLower(inputLower);
            toLower(nameLower);
            if (strcmp(nameLower, inputLower) == 0)
                matched = 1;
        }

        if (matched) {
            found++;
            printf("\n");
            printLine();
            printf("  ID      : %s\n", idStr);
            printf("  Name    : %s\n", name);
            printf("  Age     : %s\n", ageStr);
            printf("  Major   : %s\n", major);
            printf("  Section : %s\n", section);
            printLine();

            if (isNumber) break; // ID is unique, stop early
        }
    }

    fclose(file);

    if (found == 0) {
        printf("  No student found.\n");
    } else {
        printf(" Total matches: %d\n", found);
    }
}

// ============================================================
//  DISPLAY ALL STUDENTS
// ============================================================
void Display() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("  No student data found!\n");
        return;
    }

    char line[100];
    int  count = 0;

    printf("\n");
    printLine();
    printf("           ALL STUDENTS\n");
    printLine();

    while (fgets(line, sizeof(line), file)) {
        char temp[100];
        strncpy(temp, line, sizeof(temp) - 1);
        temp[sizeof(temp) - 1] = '\0';

        char *idStr   = strtok(temp,  ",");
        char *name    = strtok(NULL, ",");
        char *ageStr  = strtok(NULL, ",");
        char *major   = strtok(NULL, ",");
        char *section = strtok(NULL, "\n");

        if (!idStr || !name || !ageStr || !major || !section)
            continue;

        count++;
        printf("\n  Student #%d\n", count);
        printf("  ID      : %s\n", idStr);
        printf("  Name    : %s\n", name);
        printf("  Age     : %s\n", ageStr);
        printf("  Major   : %s\n", major);
        printf("  Section : %s\n", section);
    }

    fclose(file);

    if (count == 0) {
        printf("  No students recorded yet.\n");
    } else {
        printLine();
        printf("  Total Students: %d\n", count);
        printLine();
    }
}

// ============================================================
//  DELETE STUDENT
// ============================================================
void Delete() {
    int deleteID;

    printf("\n  --- Delete Student ---\n");
    printf("  Enter Student ID to delete: ");
    if (scanf("%d", &deleteID) != 1) {
        clearInput();
        printf("  Invalid ID.\n");
        return;
    }
    clearInput();

    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf(" No student data found!\n");
        return;
    }

    // Read all records into a temp file, skipping the one to delete
    FILE *temp = fopen("temp.csv", "w");
    if (temp == NULL) {
        printf(" Error creating temp file!\n");
        fclose(file);
        return;
    }

    char line[100];
    int  found = 0;

    while (fgets(line, sizeof(line), file)) {
        char copy[100];
        strncpy(copy, line, sizeof(copy) - 1);
        copy[sizeof(copy) - 1] = '\0';

        int currentID = atoi(strtok(copy, ","));

        if (currentID == deleteID) {
            found = 1;       // skip this line (don't write to temp)
        } else {
            fputs(line, temp); // keep this line
        }
    }

    fclose(file);
    fclose(temp);

    if (!found) {
        remove("temp.csv");
        printf(" Student with ID %d not found.\n", deleteID);
        return;
    }

    // Replace original file with temp file
    remove(FILE_NAME);
    rename("temp.csv", FILE_NAME);

    printf(" Student with ID %d deleted successfully!\n", deleteID);
}

// ============================================================
//  UPDATE STUDENT
// ============================================================
void Update() {
    int updateID;

    printf("\n  --- Update Student ---\n");
    printf("  Enter Student ID to update: ");
    if (scanf("%d", &updateID) != 1) {
        clearInput();
        printf(" Invalid ID.\n");
        return;
    }
    clearInput();

    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf(" No student data found!\n");
        return;
    }

    FILE *temp = fopen("temp.csv", "w");
    if (temp == NULL) {
        printf(" Error creating temp file!\n");
        fclose(file);
        return;
    }

    char line[100];
    int  found = 0;

    while (fgets(line, sizeof(line), file)) {
        char copy[100];
        strncpy(copy, line, sizeof(copy) - 1);
        copy[sizeof(copy) - 1] = '\0';

        int currentID = atoi(strtok(copy, ","));

        if (currentID == updateID) {
            found = 1;

            // Show current data
            char display[100];
            strncpy(display, line, sizeof(display) - 1);
            display[sizeof(display) - 1] = '\0';

            char *idStr   = strtok(display, ",");
            char *name    = strtok(NULL, ",");
            char *ageStr  = strtok(NULL, ",");
            char *major   = strtok(NULL, ",");
            char *section = strtok(NULL, "\n");

            printf("\n  Current Data:\n");
            printf("  ID: %s | Name: %s | Age: %s | Major: %s | Section: %s\n",
                   idStr, name, ageStr, major, section);

            // Get new data
            struct Student s;
            s.id = updateID;

            printf("\n  Enter new Name    (current: %s): ", name);
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            if (s.name[0] == '\0') strncpy(s.name, name, sizeof(s.name) - 1);

            printf("  Enter new Age     (current: %s): ", ageStr);
            char ageInput[10];
            fgets(ageInput, sizeof(ageInput), stdin);
            ageInput[strcspn(ageInput, "\n")] = 0;
            s.age = (ageInput[0] != '\0') ? atoi(ageInput) : atoi(ageStr);

            printf("  Enter new Major   (current: %s): ", major);
            fgets(s.major, sizeof(s.major), stdin);
            s.major[strcspn(s.major, "\n")] = 0;
            if (s.major[0] == '\0') strncpy(s.major, major, sizeof(s.major) - 1);

            printf("  Enter new Section (current: %s): ", section);
            fgets(s.section, sizeof(s.section), stdin);
            s.section[strcspn(s.section, "\n")] = 0;
            if (s.section[0] == '\0') strncpy(s.section, section, sizeof(s.section) - 1);

            // Write updated record
            fprintf(temp, "%d,%s,%d,%s,%s\n",
                    s.id, s.name, s.age, s.major, s.section);
        } else {
            fputs(line, temp); // keep unchanged records
        }
    }

    fclose(file);
    fclose(temp);

    if (!found) {
        remove("temp.csv");
        printf(" Student with ID %d not found.\n", updateID);
        return;
    }

    remove(FILE_NAME);
    rename("temp.csv", FILE_NAME);

    printf("  Student updated successfully!\n");
    printf("  Tip: Press Enter to keep current value unchanged.\n");
}

// ============================================================
//  EXIT
// ============================================================
void Exit() {
    printf("\n  Goodbye!\n\n");
}
