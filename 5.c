#include <stdio.h>
#include <stdlib.h>

struct Rental {
    char customerName[50];
    float duration;       
    float cost;          
};

float calculateCost(float duration) {
    float ratePerHour = 500;  
    return duration * ratePerHour;
}

int main() {
    int n, extra, i;
    struct Rental *rentals;

    printf("Enter number of initial rentals: ");
    scanf("%d", &n);
    getchar();

    rentals = (struct Rental*) malloc(n * sizeof(struct Rental));
    if (!rentals) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("\nEnter rental details:\n");
    for (i = 0; i < n; i++) {
        printf("\nRental %d\n", i + 1);

        printf("Enter Customer Name: ");
        fgets(rentals[i].customerName, 50, stdin);
        rentals[i].customerName[strcspn(rentals[i].customerName, "\n")] = '\0';

        printf("Enter Rental Duration (in hours or days): ");
        scanf("%f", &rentals[i].duration);
        getchar();

        rentals[i].cost = calculateCost(rentals[i].duration);
    }

    printf("\nEnter number of additional rentals: ");
    scanf("%d", &extra);
    getchar();

    rentals = (struct Rental*) realloc(rentals, (n + extra) * sizeof(struct Rental));
    if (!rentals) {
        printf("Memory reallocation failed!\n");
        return 1;
    }

    for (i = n; i < n + extra; i++) {
        printf("\nRental %d\n", i + 1);

        printf("Enter Customer Name: ");
        fgets(rentals[i].customerName, 50, stdin);
        rentals[i].customerName[strcspn(rentals[i].customerName, "\n")] = '\0';

        printf("Enter Rental Duration (in hours or days): ");
        scanf("%f", &rentals[i].duration);
        getchar();

        rentals[i].cost = calculateCost(rentals[i].duration);
    }

    int totalRentals = n + extra;

    float totalTime = 0;
    float maxDuration = rentals[0].duration;

    for (i = 0; i < totalRentals; i++) {
        totalTime += rentals[i].duration;

        if (rentals[i].duration > maxDuration)
            maxDuration = rentals[i].duration;
    }

    printf("\nRental Summary\n");
    printf("Total Rentals Today: %d\n", totalRentals);
    printf("Total Rental Time: %.2f\n", totalTime);
    printf("Highest Rental Duration: %.2f\n", maxDuration);

    FILE *fp = fopen("Rental_Invoices.txt", "w");
    if (!fp) {
        printf("File error\n");
        free(rentals);
        return 1;
    }

    fprintf(fp, "Car Rental Invoices\n");
    fprintf(fp, "\n");

    for (i = 0; i < totalRentals; i++) {
        fprintf(fp, "Customer: %s\n", rentals[i].customerName);
        fprintf(fp, "Rental Duration: %.2f\n", rentals[i].duration);
        fprintf(fp, "Total Cost: Rs %.2f\n", rentals[i].cost);
    }

    fprintf(fp, "Summary:\n");
    fprintf(fp, "Total Rental Time: %.2f\n", totalTime);
    fprintf(fp, "Highest Rental Duration: %.2f\n", maxDuration);

    fclose(fp);
    free(rentals);

    printf("\nInvoices saved to Rental_Invoices.txt successfully!\n");
    return 0;
}
