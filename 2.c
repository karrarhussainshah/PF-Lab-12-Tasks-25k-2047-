#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char studentName[50];
    char rollNumber[20];
    int seatNumber;
};

int isAlnumManual(char ch) {
    if ((ch >= 'A' && ch <= 'Z') ||
        (ch >= 'a' && ch <= 'z') ||
        (ch >= '0' && ch <= '9'))
        return 1;
    return 0;
}

int validateRollRecursive(char *str) {
    if (*str == '\0')
        return 1;

    if (!isAlnumManual(*str))
        return 0;

    return validateRollRecursive(str + 1);
}

int main() {
    int n, extra, i;
    struct Student *students;

    printf("Enter number of students to allocate seats: ");
    scanf("%d", &n);
    getchar(); 

    students = (struct Student*) malloc(n * sizeof(struct Student));
    if (!students) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("\nEnter student data:\n");
    for (i = 0; i < n; i++) {

        printf("\nStudent %d\n", i + 1);

        printf("Enter Student Name: ");
        fgets(students[i].studentName, 50, stdin);
        students[i].studentName[strcspn(students[i].studentName, "\n")] = '\0';

        do {
            printf("Enter Roll Number (alphanumeric): ");
            fgets(students[i].rollNumber, 20, stdin);
            students[i].rollNumber[strcspn(students[i].rollNumber, "\n")] = '\0';

            if (!validateRollRecursive(students[i].rollNumber))
                printf("Invalid roll number! Only A–Z, a–z, 0–9 allowed.\n");

        } while (!validateRollRecursive(students[i].rollNumber));

        printf("Enter Seat Number: ");
        scanf("%d", &students[i].seatNumber);
        getchar();
    }

    printf("\nEnter number of additional students to add: ");
    scanf("%d", &extra);
    getchar();

    students = (struct Student*) realloc(students, (n + extra) * sizeof(struct Student));
    if (!students) {
        printf("Memory reallocation failed!\n");
        return 1;
    }

    printf("\nEnter additional student data:\n");
    for (i = n; i < n + extra; i++) {

        printf("\nStudent %d\n", i + 1);

        printf("Enter Student Name: ");
        fgets(students[i].studentName, 50, stdin);
        students[i].studentName[strcspn(students[i].studentName, "\n")] = '\0';

        do {
            printf("Enter Roll Number (alphanumeric): ");
            fgets(students[i].rollNumber, 20, stdin);
            students[i].rollNumber[strcspn(students[i].rollNumber, "\n")] = '\0';

            if (!validateRollRecursive(students[i].rollNumber))
                printf("Invalid roll number! Only A–Z, a–z, 0–9 allowed.\n");

        } while (!validateRollRecursive(students[i].rollNumber));

        printf("Enter Seat Number: ");
        scanf("%d", &students[i].seatNumber);
        getchar();
    }

    int total = n + extra;

    FILE *fp = fopen("seating.txt", "w");
    if (fp == NULL) {
        printf("Error writing to seating.txt!\n");
        free(students);
        return 1;
    }

    fprintf(fp, "University Exam Seating Plan\n");
    fprintf(fp, "\n");

    for (i = 0; i < total; i++) {
        fprintf(fp, "Student %d:\n", i + 1);
        fprintf(fp, "Name: %s\n", students[i].studentName);
        fprintf(fp, "Roll Number: %s\n", students[i].rollNumber);
        fprintf(fp, "Seat Number: %d\n\n", students[i].seatNumber);
    }

    fclose(fp);
    free(students);

    printf("\nSeating plan saved to seating.txt successfully!\n");
    return 0;
}
