#include "student.h"
#include "user.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define USER_FILE "users.txt"

static void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int readInt(const char *prompt) {
    int value;
    int ok;
    do {
        printf("%s", prompt);
        ok = scanf("%d", &value);
        clearInput();
        if (ok != 1) {
            printf("Invalid input. Please enter a number.\n");
        }
    } while (ok != 1);
    return value;
}

static float readScore(const char *prompt) {
    float value;
    int ok;
    do {
        printf("%s", prompt);
        ok = scanf("%f", &value);
        clearInput();
        if (ok != 1 || value < 0.0f || value > 100.0f) {
            printf("Score must be a number from 0 to 100.\n");
            ok = 0;
        }
    } while (ok != 1);
    return value;
}

static void readText(const char *prompt, char *buffer, int size) {
    int ok = 0;
    while (!ok) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            }
            if (buffer[0] != '\0') {
                ok = 1;
            } else {
                printf("Input cannot be empty.\n");
            }
        }
    }
}

static void pauseScreen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

static void addStudentMenu(Student **students, User **users) {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    char className[CLASS_LEN];
    float chinese;
    float math;
    float english;
    Student *student;
    User *user;
    char defaultPassword[] = "123456";

    readText("Student ID: ", id, ID_LEN);
    if (findStudentById(*students, id) != NULL) {
        printf("The student ID already exists.\n");
        return;
    }
    readText("Name: ", name, NAME_LEN);
    readText("Gender: ", gender, GENDER_LEN);
    readText("Class: ", className, CLASS_LEN);
    chinese = readScore("Chinese score: ");
    math = readScore("Math score: ");
    english = readScore("English score: ");

    student = createStudent(id, name, gender, className, chinese, math, english);
    if (addStudent(students, student) == 1) {
        user = createUser(id, defaultPassword, "student", id);
        if (addUser(users, user) != 1) {
            free(user);
        }
        printf("Student added. Default student account: %s / %s\n", id, defaultPassword);
    } else {
        free(student);
        printf("Failed to add student.\n");
    }
}

static void deleteStudentMenu(Student **students, User **users) {
    char id[ID_LEN];
    char confirm[8];
    Student *student;

    readText("Student ID to delete: ", id, ID_LEN);
    student = findStudentById(*students, id);
    if (student == NULL) {
        printf("Student not found.\n");
        return;
    }
    printStudentHeader();
    printStudent(student);
    readText("Confirm delete? (y/n): ", confirm, sizeof(confirm));
    if (confirm[0] == 'y' || confirm[0] == 'Y') {
        if (deleteStudent(students, id)) {
            deleteUser(users, id);
            printf("Deleted successfully.\n");
        }
    } else {
        printf("Delete cancelled.\n");
    }
}

static void updateStudentMenu(Student *students) {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    char className[CLASS_LEN];
    float chinese;
    float math;
    float english;

    readText("Student ID to update: ", id, ID_LEN);
    if (findStudentById(students, id) == NULL) {
        printf("Student not found.\n");
        return;
    }
    readText("New name: ", name, NAME_LEN);
    readText("New gender: ", gender, GENDER_LEN);
    readText("New class: ", className, CLASS_LEN);
    chinese = readScore("New Chinese score: ");
    math = readScore("New Math score: ");
    english = readScore("New English score: ");

    if (updateStudent(students, id, name, gender, className, chinese, math, english)) {
        printf("Updated successfully.\n");
    }
}

static void searchStudentMenu(Student *students) {
    int choice = readInt("1. Search by ID\n2. Search by name\nChoose: ");
    if (choice == 1) {
        char id[ID_LEN];
        Student *student;
        readText("Student ID: ", id, ID_LEN);
        student = findStudentById(students, id);
        if (student == NULL) {
            printf("Student not found.\n");
        } else {
            printStudentHeader();
            printStudent(student);
        }
    } else if (choice == 2) {
        char name[NAME_LEN];
        Student *student;
        readText("Name: ", name, NAME_LEN);
        student = findStudentByName(students, name);
        if (student == NULL) {
            printf("Student not found.\n");
        } else {
            printStudentHeader();
            printStudent(student);
        }
    } else {
        printf("Invalid choice.\n");
    }
}

static void changeCurrentPassword(User *users, const char *username) {
    char oldPassword[PASSWORD_LEN];
    char newPassword[PASSWORD_LEN];
    readText("Old password: ", oldPassword, PASSWORD_LEN);
    readText("New password: ", newPassword, PASSWORD_LEN);
    if (changePassword(users, username, oldPassword, newPassword)) {
        printf("Password changed successfully.\n");
    } else {
        printf("Old password is incorrect.\n");
    }
}

static void teacherMenu(Student **students, User **users, const char *username) {
    int running = 1;
    while (running) {
        printf("\n===== Teacher Menu (%s) =====\n", username);
        printf("1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Update student\n");
        printf("4. Search student\n");
        printf("5. Show all students\n");
        printf("6. Sort by total score\n");
        printf("7. Statistics\n");
        printf("8. Save data\n");
        printf("9. Change password\n");
        printf("0. Logout\n");
        switch (readInt("Choose: ")) {
        case 1:
            addStudentMenu(students, users);
            break;
        case 2:
            deleteStudentMenu(students, users);
            break;
        case 3:
            updateStudentMenu(*students);
            break;
        case 4:
            searchStudentMenu(*students);
            break;
        case 5:
            printAllStudents(*students);
            break;
        case 6:
            sortStudentsByTotalDesc(students);
            printf("Sorted by total score descending.\n");
            printAllStudents(*students);
            break;
        case 7:
            printStatistics(*students);
            break;
        case 8:
            printf("Saved %d students and %d users.\n",
                   saveStudents(*students, STUDENT_FILE),
                   saveUsers(*users, USER_FILE));
            break;
        case 9:
            changeCurrentPassword(*users, username);
            saveUsers(*users, USER_FILE);
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("Invalid choice.\n");
        }
        if (running) {
            pauseScreen();
        }
    }
}

static void studentMenu(Student *students, User *users, User *currentUser) {
    int running = 1;
    while (running) {
        printf("\n===== Student Menu (%s) =====\n", currentUser->username);
        printf("1. View my score\n");
        printf("2. Change password\n");
        printf("0. Logout\n");
        switch (readInt("Choose: ")) {
        case 1: {
            Student *student = findStudentById(students, currentUser->bindStudentId);
            if (student == NULL) {
                printf("Your student information was not found.\n");
            } else {
                printStudentHeader();
                printStudent(student);
            }
            break;
        }
        case 2:
            changeCurrentPassword(users, currentUser->username);
            saveUsers(users, USER_FILE);
            break;
        case 0:
            running = 0;
            break;
        default:
            printf("Invalid choice.\n");
        }
        if (running) {
            pauseScreen();
        }
    }
}

static void ensureInitialData(Student **students, User **users) {
    int studentLoaded = loadStudents(students, STUDENT_FILE);
    int userLoaded = loadUsers(users, USER_FILE);

    if (studentLoaded == 0) {
        initDefaultStudents(students);
        saveStudents(*students, STUDENT_FILE);
    }
    if (userLoaded == 0) {
        initDefaultUsers(users);
        saveUsers(*users, USER_FILE);
    }
}

int main(void) {
    Student *students = NULL;
    User *users = NULL;
    int running = 1;

    ensureInitialData(&students, &users);

    while (running) {
        char username[USERNAME_LEN];
        char password[PASSWORD_LEN];
        User *currentUser;

        printf("\n===== Student Score Management System =====\n");
        printf("Default teacher account: teacher / 123456\n");
        printf("Student demo account: 2026001 / 123456\n");
        printf("1. Login\n");
        printf("0. Exit\n");

        if (readInt("Choose: ") == 0) {
            running = 0;
            break;
        }

        readText("Username: ", username, USERNAME_LEN);
        readText("Password: ", password, PASSWORD_LEN);
        currentUser = login(users, username, password);
        if (currentUser == NULL) {
            printf("Login failed. Please check username and password.\n");
            continue;
        }

        if (strcmp(currentUser->role, "teacher") == 0) {
            teacherMenu(&students, &users, currentUser->username);
        } else if (strcmp(currentUser->role, "student") == 0) {
            studentMenu(students, users, currentUser);
        } else {
            printf("Unknown role. Please contact administrator.\n");
        }
    }

    saveStudents(students, STUDENT_FILE);
    saveUsers(users, USER_FILE);
    freeStudents(students);
    freeUsers(users);
    printf("Data saved. Goodbye.\n");
    return 0;
}
