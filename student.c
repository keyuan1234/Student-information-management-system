#include "student.h"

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

Student *createStudent(const char *id, const char *name, const char *gender,
                       const char *className, float chinese, float math,
                       float english) {
    Student *student = (Student *)malloc(sizeof(Student));
    if (student == NULL) {
        return NULL;
    }

    copyText(student->id, id, ID_LEN);
    copyText(student->name, name, NAME_LEN);
    copyText(student->gender, gender, GENDER_LEN);
    copyText(student->className, className, CLASS_LEN);
    student->chinese = chinese;
    student->math = math;
    student->english = english;
    student->next = NULL;
    return student;
}

void freeStudents(Student *head) {
    while (head != NULL) {
        Student *next = head->next;
        free(head);
        head = next;
    }
}

int addStudent(Student **head, Student *student) {
    Student *tail;
    if (head == NULL || student == NULL) {
        return 0;
    }
    if (findStudentById(*head, student->id) != NULL) {
        return -1;
    }
    if (*head == NULL) {
        *head = student;
        return 1;
    }
    tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = student;
    return 1;
}

int deleteStudent(Student **head, const char *id) {
    Student *current;
    Student *previous = NULL;

    if (head == NULL || *head == NULL) {
        return 0;
    }

    current = *head;
    while (current != NULL) {
        if (strcmp(current->id, id) == 0) {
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

Student *findStudentById(Student *head, const char *id) {
    while (head != NULL) {
        if (strcmp(head->id, id) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

Student *findStudentByName(Student *head, const char *name) {
    while (head != NULL) {
        if (strcmp(head->name, name) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

int updateStudent(Student *head, const char *id, const char *name,
                  const char *gender, const char *className, float chinese,
                  float math, float english) {
    Student *student = findStudentById(head, id);
    if (student == NULL) {
        return 0;
    }
    copyText(student->name, name, NAME_LEN);
    copyText(student->gender, gender, GENDER_LEN);
    copyText(student->className, className, CLASS_LEN);
    student->chinese = chinese;
    student->math = math;
    student->english = english;
    return 1;
}

float totalScore(const Student *student) {
    if (student == NULL) {
        return 0.0f;
    }
    return student->chinese + student->math + student->english;
}

float averageScore(const Student *student) {
    return totalScore(student) / 3.0f;
}

void printStudentHeader(void) {
    printf("%-12s %-12s %-8s %-12s %8s %8s %8s %8s %8s\n",
           "ID", "Name", "Gender", "Class", "Chinese", "Math", "English",
           "Total", "Average");
    printf("--------------------------------------------------------------------------------\n");
}

void printStudent(const Student *student) {
    if (student == NULL) {
        return;
    }
    printf("%-12s %-12s %-8s %-12s %8.1f %8.1f %8.1f %8.1f %8.1f\n",
           student->id, student->name, student->gender, student->className,
           student->chinese, student->math, student->english,
           totalScore(student), averageScore(student));
}

void printAllStudents(Student *head) {
    if (head == NULL) {
        printf("No student records.\n");
        return;
    }
    printStudentHeader();
    while (head != NULL) {
        printStudent(head);
        head = head->next;
    }
}

void sortStudentsByTotalDesc(Student **head) {
    Student *sorted = NULL;
    Student *current;

    if (head == NULL) {
        return;
    }

    current = *head;
    while (current != NULL) {
        Student *next = current->next;
        if (sorted == NULL || totalScore(current) > totalScore(sorted)) {
            current->next = sorted;
            sorted = current;
        } else {
            Student *scan = sorted;
            while (scan->next != NULL &&
                   totalScore(scan->next) >= totalScore(current)) {
                scan = scan->next;
            }
            current->next = scan->next;
            scan->next = current;
        }
        current = next;
    }
    *head = sorted;
}

void printStatistics(Student *head) {
    int count = 0;
    float chineseSum = 0.0f;
    float mathSum = 0.0f;
    float englishSum = 0.0f;
    Student *highest = NULL;
    Student *lowest = NULL;

    if (head == NULL) {
        printf("No data available for statistics.\n");
        return;
    }

    while (head != NULL) {
        if (highest == NULL || totalScore(head) > totalScore(highest)) {
            highest = head;
        }
        if (lowest == NULL || totalScore(head) < totalScore(lowest)) {
            lowest = head;
        }
        chineseSum += head->chinese;
        mathSum += head->math;
        englishSum += head->english;
        count++;
        head = head->next;
    }

    printf("Student count: %d\n", count);
    printf("Average Chinese: %.2f\n", chineseSum / count);
    printf("Average Math: %.2f\n", mathSum / count);
    printf("Average English: %.2f\n", englishSum / count);
    printf("Highest total score:\n");
    printStudentHeader();
    printStudent(highest);
    printf("Lowest total score:\n");
    printStudentHeader();
    printStudent(lowest);
}

int loadStudents(Student **head, const char *filename) {
    FILE *file;
    char line[256];
    int count = 0;

    if (head == NULL) {
        return 0;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    freeStudents(*head);
    *head = NULL;

    while (fgets(line, sizeof(line), file) != NULL) {
        char id[ID_LEN];
        char name[NAME_LEN];
        char gender[GENDER_LEN];
        char className[CLASS_LEN];
        float chinese;
        float math;
        float english;

        if (sscanf(line, "%19[^|]|%39[^|]|%9[^|]|%29[^|]|%f|%f|%f",
                   id, name, gender, className, &chinese, &math,
                   &english) == 7) {
            Student *student = createStudent(id, name, gender, className,
                                             chinese, math, english);
            if (student != NULL && addStudent(head, student) == 1) {
                count++;
            } else {
                free(student);
            }
        }
    }

    fclose(file);
    return count;
}

int saveStudents(Student *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (head != NULL) {
        fprintf(file, "%s|%s|%s|%s|%.1f|%.1f|%.1f\n",
                head->id, head->name, head->gender, head->className,
                head->chinese, head->math, head->english);
        count++;
        head = head->next;
    }

    fclose(file);
    return count;
}

int initDefaultStudents(Student **head) {
    int added = 0;
    if (head == NULL) {
        return 0;
    }
    added += addStudent(head, createStudent("2026001", "LiMing", "M", "CS01", 88, 92, 85)) == 1;
    added += addStudent(head, createStudent("2026002", "WangFang", "F", "CS01", 95, 90, 91)) == 1;
    added += addStudent(head, createStudent("2026003", "ZhangWei", "M", "CS02", 76, 81, 79)) == 1;
    return added;
}

int studentCount(Student *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}
