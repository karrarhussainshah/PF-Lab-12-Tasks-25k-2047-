#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Checkout {
    char bookTitle[100];
    char memberID[30];
    int checkoutTime;     
    int returnDueDays;   
    int dueDate;           
};

int main() {
    int n, extra, i;
    struct Checkout *log;

    printf("Enter number of checkout entries to record: ");
    scanf("%d", &n);
    getchar(); 

    log = (struct Checkout*) malloc(n * sizeof(struct Checkout));
    if (!log) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("\nEnter checkout log entries:\n");
    for (i = 0; i < n; i++) {
        printf("\nEntry %d\n", i + 1);

        printf("Enter Book Title: ");
        fgets(log[i].bookTitle, 100, stdin);
        log[i].bookTitle[strcspn(log[i].bookTitle, "\n")] = '\0';

        printf("Enter Member ID: ");
        fgets(log[i].memberID, 30, stdin);
        log[i].memberID[strcspn(log[i].memberID, "\n")] = '\0';

        printf("Enter Checkout Time (0–23): ");
        scanf("%d", &log[i].checkoutTime);

        printf("Enter Return Due Days: ");
        scanf("%d", &log[i].returnDueDays);
        getchar();

        log[i].dueDate = log[i].returnDueDays;
    }

    printf("\nEnter number of additional entries to add: ");
    scanf("%d", &extra);
    getchar();

    log = (struct Checkout*) realloc(log, (n + extra) * sizeof(struct Checkout));
    if (!log) {
        printf("Memory reallocation failed\n");
        return 1;
    }

    for (i = n; i < n + extra; i++) {
        printf("\nEntry %d\n", i + 1);

        printf("Enter Book Title: ");
        fgets(log[i].bookTitle, 100, stdin);
        log[i].bookTitle[strcspn(log[i].bookTitle, "\n")] = '\0';

        printf("Enter Member ID: ");
        fgets(log[i].memberID, 30, stdin);
        log[i].memberID[strcspn(log[i].memberID, "\n")] = '\0';

        printf("Enter Checkout Time (0–23): ");
        scanf("%d", &log[i].checkoutTime);

        printf("Enter Return Due Days: ");
        scanf("%d", &log[i].returnDueDays);
        getchar();

        log[i].dueDate = log[i].returnDueDays;
    }

    int total = n + extra;

    FILE *fp = fopen("library_log.csv", "a");
    if (!fp) {
        printf("Error opening library_log.csv\n");
        free(log);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    if (size == 0) {
        fprintf(fp, "Book Title,Member ID,Checkout Time,Return Due Days,Due Date (Days)\n");
    }

    for (i = 0; i < total; i++) {
        fprintf(fp, "%s,%s,%d,%d,%d\n",
                log[i].bookTitle,
                log[i].memberID,
                log[i].checkoutTime,
                log[i].returnDueDays,
                log[i].dueDate);
    }

    fclose(fp);
    free(log);

    printf("\nLibrary checkout logs saved to library_log.csv successfully\n");
    return 0;
}
