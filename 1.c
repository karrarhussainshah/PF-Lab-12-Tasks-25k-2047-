#include <stdio.h>
#include <stdlib.h>

int main() {
    int *steps = NULL;
    int hours, addHours, threshold;
    int totalHours, i;

    printf("Enter initial number of hours: ");
    scanf("%d", &hours);

    steps = (int*) malloc(hours * sizeof(int));
    if (!steps) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("\nEnter steps for each hour:\n");
    for (i = 0; i < hours; i++) {
        printf("Hour %d: ", i + 1);
        scanf("%d", (steps + i));
    }

    printf("\nEnter number of additional hours to add: ");
    scanf("%d", &addHours);

    totalHours = hours + addHours;

    steps = (int*) realloc(steps, totalHours * sizeof(int));
    if (!steps) {
        printf("Memory reallocation failed!\n");
        return 1;
    }

    for (i = hours; i < totalHours; i++) {
        printf("Hour %d: ", i + 1);
        scanf("%d", (steps + i));
    }

    int max = *(steps);
    int total = 0;
    int aboveCount = 0;

    printf("\nEnter threshold value: ");
    scanf("%d", &threshold);

    for (i = 0; i < totalHours; i++) {
        total += *(steps + i);
        if (*(steps + i) > max) max = *(steps + i);
        if (*(steps + i) > threshold) aboveCount++;
    }

    printf("\nFitness Tracker Summary\n");
    printf("Total Hours Recorded: %d\n", totalHours);
    printf("Total Steps: %d\n", total);
    printf("Maximum Steps in an Hour: %d\n", max);
    printf("Hours above threshold (%d): %d\n", threshold, aboveCount);

    FILE *fp = fopen("fitness_tracker.txt", "w");
    if (fp == NULL) {
        printf("Error writing to file\n");
        return 1;
    }

    fprintf(fp, "Fitness Tracker Data\n");
    fprintf(fp, "\n");
    for (i = 0; i < totalHours; i++) {
        fprintf(fp, "Hour %d: %d steps\n", i + 1, *(steps + i));
    }
    fprintf(fp, "\nTotal Steps: %d\n", total);
    fprintf(fp, "Maximum Steps: %d\n", max);
    fprintf(fp, "Hours above threshold (%d): %d\n", threshold, aboveCount);

    fclose(fp);
    free(steps);

    printf("\nData saved to fitness_tracker.txt successfully.\n");

    return 0;
}
