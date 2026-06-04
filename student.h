#ifndef STUDENT_H
#define STUDENT_H

#define ID_LEN 20
#define NAME_LEN 40
#define GENDER_LEN 10
#define CLASS_LEN 30

typedef struct Student {
    char id[ID_LEN];
    char name[NAME_LEN];
    char gender[GENDER_LEN];
    char className[CLASS_LEN];
    float chinese;
    float math;
    float english;
    struct Student *next;
} Student;

Student *createStudent(const char *id, const char *name, const char *gender,
                       const char *className, float chinese, float math,
                       float english);
void freeStudents(Student *head);
int addStudent(Student **head, Student *student);
int deleteStudent(Student **head, const char *id);
Student *findStudentById(Student *head, const char *id);
Student *findStudentByName(Student *head, const char *name);
int updateStudent(Student *head, const char *id, const char *name,
                  const char *gender, const char *className, float chinese,
                  float math, float english);
void printStudentHeader(void);
void printStudent(const Student *student);
void printAllStudents(Student *head);
void sortStudentsByTotalDesc(Student **head);
void printStatistics(Student *head);
int loadStudents(Student **head, const char *filename);
int saveStudents(Student *head, const char *filename);
int initDefaultStudents(Student **head);
float totalScore(const Student *student);
float averageScore(const Student *student);
int studentCount(Student *head);

#endif
