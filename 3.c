#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, extra, i;
    float *temp;

    printf("Enter number of temperature readings: ");
    scanf("%d", &n);

    temp = (float*) malloc(n * sizeof(float));
    if (!temp) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("\nEnter temperature readings:\n");
    for (i = 0; i < n; i++) {
        printf("Reading %d: ", i + 1);
        scanf("%f", (temp + i));
    }

    printf("\nEnter additional number of readings to add: ");
    scanf("%d", &extra);

    temp = (float*) realloc(temp, (n + extra) * sizeof(float));
    if (!temp) {
        printf("Memory reallocation failed!\n");
        return 1;
    }

    for (i = n; i < n + extra; i++) {
        printf("Reading %d: ", i + 1);
        scanf("%f", (temp + i));
    }

    int total = n + extra;

    float highest = *(temp);
    float lowest = *(temp);
    int alertCount = 0;
    float threshold;

    printf("\nEnter alert threshold temperature: ");
    scanf("%f", &threshold);

    for (i = 0; i < total; i++) {
        float value = *(temp + i);

        if (value > highest) highest = value;
        if (value < lowest) lowest = value;
        if (value > threshold) alertCount++;
    }

    printf("\nTemperature Summary\n");
    printf("Total readings: %d\n", total);
    printf("Highest temperature: %.2f\n", highest);
    printf("Lowest temperature: %.2f\n", lowest);
    printf("Readings above threshold (%.2f): %d\n", threshold, alertCount);

    FILE *fp = fopen("temperature_summary.txt", "w");
    if (!fp) {
        printf("Error writing to file\n");
        free(temp);
        return 1;
    }

    fprintf(fp, "Temperature Monitoring Summary\n");
    fprintf(fp, "\n");

    for (i = 0; i < total; i++) {
        fprintf(fp, "Reading %d: %.2f°C\n", i + 1, *(temp + i));
    }

    fprintf(fp, "\nHighest Temperature: %.2f°C\n", highest);
    fprintf(fp, "Lowest Temperature: %.2f°C\n", lowest);
    fprintf(fp, "Readings above Threshold (%.2f°C): %d\n", threshold, alertCount);

    fclose(fp);
    free(temp);

    printf("\nSummary saved to temperature_summary.txt successfully!\n");
    return 0;
}
