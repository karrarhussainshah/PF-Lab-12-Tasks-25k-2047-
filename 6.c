#include <stdio.h>
#include <stdlib.h>

int totalRecursive(int *arr, int n) {
    if (n == 0)
        return 0;
    return arr[n - 1] + totalRecursive(arr, n - 1);
}

int main() {
    int gates, extra, i;

    printf("Enter number of entry gates: ");
    scanf("%d", &gates);

    int *attendance = (int *)malloc(gates * sizeof(int));

    if (!attendance) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (i = 0; i < gates; i++) {
        printf("Enter headcount at Gate %d: ", i + 1);
        scanf("%d", &attendance[i]);
    }

    printf("Enter number of additional gates to add: ");
    scanf("%d", &extra);

    if (extra > 0) {
        attendance = (int *)realloc(attendance, (gates + extra) * sizeof(int));
        if (!attendance) {
            printf("Memory reallocation failed\n");
            return 1;
        }

        for (i = gates; i < gates + extra; i++) {
            printf("Enter headcount at Gate %d: ", i + 1);
            scanf("%d", &attendance[i]);
        }

        gates += extra;
    }

    int maxGate = 0;
    for (i = 1; i < gates; i++) {
        if (attendance[i] > attendance[maxGate])
            maxGate = i;
    }

    int total = totalRecursive(attendance, gates);

    char timestamp[50];
    printf("Enter timestamp (e.g., 12-12-2025 14:30): ");
    getchar();  
    fgets(timestamp, sizeof(timestamp), stdin);

    FILE *fp = fopen("attendance.txt", "a");
    if (!fp) {
        printf("File writing error\n");
        return 1;
    }

    fprintf(fp, "Attendance Report - %s", timestamp);
    fprintf(fp, "\n");
    for (i = 0; i < gates; i++)
    {
        fprintf(fp, "Gate %d: %d attendees\n", i + 1, attendance[i]);
    }
    fprintf(fp, "Total Attendees: %d\n", total);
    fprintf(fp, "Gate with Highest Attendance: Gate %d (%d attendees)\n", maxGate + 1, attendance[maxGate]);
    fprintf(fp, "\n");

    fclose(fp);
    printf("\nAttendance data saved successfully to attendance.txt!\n");

    free(attendance);
    return 0;
}
