#ifndef USER_H
#define USER_H

#define USERNAME_LEN 30
#define PASSWORD_LEN 30
#define ROLE_LEN 10
#define BIND_ID_LEN 20

typedef struct User {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    char role[ROLE_LEN];
    char bindStudentId[BIND_ID_LEN];
    struct User *next;
} User;

User *createUser(const char *username, const char *password, const char *role,
                 const char *bindStudentId);
void freeUsers(User *head);
int addUser(User **head, User *user);
int deleteUser(User **head, const char *username);
User *findUser(User *head, const char *username);
User *login(User *head, const char *username, const char *password);
int changePassword(User *head, const char *username, const char *oldPassword,
                   const char *newPassword);
int loadUsers(User **head, const char *filename);
int saveUsers(User *head, const char *filename);
int initDefaultUsers(User **head);

#endif
