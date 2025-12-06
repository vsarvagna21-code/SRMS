#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE    "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    int   roll;
    char  name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

/* ---------- FUNCTION PROTOTYPES ---------- */
int  loginSystem();
void mainMenu();
void adminMenu();
void staffMenu();
void userMenu();
void guestMenu();

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void showStatistics();   // NEW

/* ----------------- MAIN ------------------ */
int main(void) {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

/* ------------- LOGIN SYSTEM -------------- */
int loginSystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];

    printf("===== LOGIN =====\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: %s not found!\n", CREDENTIAL_FILE);
        return 0;
    }

    while (fscanf(fp, "%49s %49s %9s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0) {
            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            printf("\nLogin successful. Welcome, %s (%s).\n",
                   currentUser, currentRole);
            return 1;
        }
    }

    fclose(fp);
    printf("\nInvalid username or password.\n");
    return 0;
}

/* -------------- MAIN MENU ---------------- */
void mainMenu() {
    if      (strcmp(currentRole, "ADMIN") == 0)  adminMenu();
    else if (strcmp(currentRole, "STAFF") == 0)  staffMenu();
    else if (strcmp(currentRole, "USER")  == 0)  userMenu();
    else                                         guestMenu();
}

/* -------------- ADMIN MENU --------------- */
void adminMenu() {
    int choice;
    do {
        printf("\n========== ADMIN MENU ==========\n");
        printf("Logged in as: %s (%s)\n", currentUser, currentRole);
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("7. Show Statistics & Topper\n");   // NEW
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            choice = 0;
        }

        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayStudents();  break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6: printf("Logging out...\n"); return;
            case 7: showStatistics();   break;    // NEW
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

/* -------------- STAFF MENU --------------- */
void staffMenu() {
    int choice;
    do {
        printf("\n========== STAFF MENU ==========\n");
        printf("Logged in as: %s (%s)\n", currentUser, currentRole);
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Update Student\n");
        printf("4. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            choice = 0;
        }

        switch (choice) {
            case 1: displayStudents();  break;
            case 2: searchStudent();    break;
            case 3: updateStudent();    break;
            case 4: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

/* --------------- USER MENU --------------- */
void userMenu() {
    int choice;
    do {
        printf("\n=========== USER MENU ==========\n");
        printf("Logged in as: %s (%s)\n", currentUser, currentRole);
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            choice = 0;
        }

        switch (choice) {
            case 1: displayStudents();  break;
            case 2: searchStudent();    break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

/* -------------- GUEST MENU --------------- */
void guestMenu() {
    int choice;
    do {
        printf("\n========== GUEST MENU ==========\n");
        printf("Logged in as: %s (%s)\n", currentUser, currentRole);
        printf("1. Display Students\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            fflush(stdin);
            choice = 0;
        }

        switch (choice) {
            case 1: displayStudents();  break;
            case 2: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }
    } while (1);
}

/* ------------- ADD STUDENT --------------- */
void addStudent() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening %s for writing.\n", STUDENT_FILE);
        return;
    }

    printf("\n--- Add Student ---\n");
    printf("Enter roll: ");
    scanf("%d", &s.roll);
    printf("Enter name: ");
    scanf("%49s", s.name);
    printf("Enter marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student added successfully.\n");
}

/* ---------- DISPLAY STUDENTS ------------- */
void displayStudents() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n---- Student Records ----\n");
    printf("%-8s %-20s %-10s\n", "Roll", "Name", "Marks");
    printf("-------------------------------------------\n");

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        printf("%-8d %-20s %-10.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
}

/* ------------- SEARCH STUDENT ------------ */
void searchStudent() {
    int choice;
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n--- Search Student ---\n");
    printf("1. By Roll\n");
    printf("2. By Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int r, found = 0;
        printf("Enter roll: ");
        scanf("%d", &r);
        while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
            if (s.roll == r) {
                printf("Record found:\n");
                printf("Roll : %d\nName : %s\nMarks: %.2f\n",
                       s.roll, s.name, s.marks);
                found = 1;
                break;
            }
        }
        if (!found) printf("No record with roll %d.\n", r);
    } else if (choice == 2) {
        char target[50];
        int found = 0;
        printf("Enter name: ");
        scanf("%49s", target);
        while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
            if (strcmp(s.name, target) == 0) {
                printf("Record found:\n");
                printf("Roll : %d\nName : %s\nMarks: %.2f\n",
                       s.roll, s.name, s.marks);
                found = 1;
            }
        }
        if (!found) printf("No record with name %s.\n", target);
    } else {
        printf("Invalid search choice.\n");
    }

    fclose(fp);
}

/* ------------- UPDATE STUDENT ------------ */
void updateStudent() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    int r, found = 0;

    if (!fp || !temp) {
        printf("Error opening files for update.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("\n--- Update Student ---\n");
    printf("Enter roll to update: ");
    scanf("%d", &r);

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == r) {
            printf("Current Name : %s\n", s.name);
            printf("Current Marks: %.2f\n", s.marks);
            printf("Enter new name : ");
            scanf("%49s", s.name);
            printf("Enter new marks: ");
            scanf("%f", &s.marks);
            found = 1;
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student record updated.\n");
    else
        printf("No record with roll %d.\n", r);
}

/* ------------- DELETE STUDENT ------------ */
void deleteStudent() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");
    int r, found = 0;

    if (!fp || !temp) {
        printf("Error opening files for delete.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    printf("\n--- Delete Student ---\n");
    printf("Enter roll to delete: ");
    scanf("%d", &r);

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == r) {
            found = 1;
            continue; /* skip writing this record */
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student record deleted.\n");
    else
        printf("No record with roll %d.\n", r);
}

/* ------- STATISTICS & TOPPER (NEW) ------- */
void showStatistics() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    int   count = 0;
    float sum   = 0.0f;
    float maxM  = -1.0f;
    float minM  = 101.0f;
    struct Student topper;

    while (fscanf(fp, "%d %49s %f", &s.roll, s.name, &s.marks) == 3) {
        sum += s.marks;
        if (s.marks > maxM || maxM < 0.0f) {
            maxM = s.marks;
            topper = s;
        }
        if (s.marks < minM) {
            minM = s.marks;
        }
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo student records to analyze.\n");
        return;
    }

    float avg = sum / count;   // average marks [web:60]

    printf("\n------ Statistics ------\n");
    printf("Total students : %d\n", count);
    printf("Average marks  : %.2f\n", avg);
    printf("Highest marks  : %.2f\n", maxM);
    printf("Lowest marks   : %.2f\n", minM);

    printf("\n------ Topper ------\n");
    printf("Roll : %d\n", topper.roll);
    printf("Name : %s\n", topper.name);
    printf("Marks: %.2f\n", topper.marks);
}