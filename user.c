#include "user.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void copyText(char *dest, const char *src, int size) {
    if (size <= 0) {
        return;
    }
    strncpy(dest, src, (size_t)size - 1);
    dest[size - 1] = '\0';
}

User *createUser(const char *username, const char *password, const char *role,
                 const char *bindStudentId) {
    User *user = (User *)malloc(sizeof(User));
    if (user == NULL) {
        return NULL;
    }
    copyText(user->username, username, USERNAME_LEN);
    copyText(user->password, password, PASSWORD_LEN);
    copyText(user->role, role, ROLE_LEN);
    copyText(user->bindStudentId, bindStudentId, BIND_ID_LEN);
    user->next = NULL;
    return user;
}

void freeUsers(User *head) {
    while (head != NULL) {
        User *next = head->next;
        free(head);
        head = next;
    }
}

int addUser(User **head, User *user) {
    User *tail;
    if (head == NULL || user == NULL) {
        return 0;
    }
    if (findUser(*head, user->username) != NULL) {
        return -1;
    }
    if (*head == NULL) {
        *head = user;
        return 1;
    }
    tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = user;
    return 1;
}

int deleteUser(User **head, const char *username) {
    User *current;
    User *previous = NULL;

    if (head == NULL || *head == NULL) {
        return 0;
    }

    current = *head;
    while (current != NULL) {
        if (strcmp(current->username, username) == 0) {
            if (previous == NULL) {
                *head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

User *findUser(User *head, const char *username) {
    while (head != NULL) {
        if (strcmp(head->username, username) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

User *login(User *head, const char *username, const char *password) {
    User *user = findUser(head, username);
    if (user != NULL && strcmp(user->password, password) == 0) {
        return user;
    }
    return NULL;
}

int changePassword(User *head, const char *username, const char *oldPassword,
                   const char *newPassword) {
    User *user = findUser(head, username);
    if (user == NULL || strcmp(user->password, oldPassword) != 0) {
        return 0;
    }
    copyText(user->password, newPassword, PASSWORD_LEN);
    return 1;
}

int loadUsers(User **head, const char *filename) {
    FILE *file;
    char line[160];
    int count = 0;

    if (head == NULL) {
        return 0;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    freeUsers(*head);
    *head = NULL;

    while (fgets(line, sizeof(line), file) != NULL) {
        char username[USERNAME_LEN];
        char password[PASSWORD_LEN];
        char role[ROLE_LEN];
        char bindStudentId[BIND_ID_LEN];

        if (sscanf(line, "%29[^|]|%29[^|]|%9[^|]|%19[^\n]",
                   username, password, role, bindStudentId) == 4) {
            User *user = createUser(username, password, role, bindStudentId);
            if (user != NULL && addUser(head, user) == 1) {
                count++;
            } else {
                free(user);
            }
        }
    }

    fclose(file);
    return count;
}

int saveUsers(User *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (head != NULL) {
        fprintf(file, "%s|%s|%s|%s\n", head->username, head->password,
                head->role, head->bindStudentId);
        count++;
        head = head->next;
    }

    fclose(file);
    return count;
}

int initDefaultUsers(User **head) {
    int added = 0;
    if (head == NULL) {
        return 0;
    }
    added += addUser(head, createUser("teacher", "123456", "teacher", "-")) == 1;
    added += addUser(head, createUser("2026001", "123456", "student", "2026001")) == 1;
    added += addUser(head, createUser("2026002", "123456", "student", "2026002")) == 1;
    added += addUser(head, createUser("2026003", "123456", "student", "2026003")) == 1;
    return added;
}
