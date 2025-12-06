#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int n, i, choice, removeIndex;
    float totalValue = 0;
    int lowStockLimit;

    printf("Enter low-stock threshold: ");
    scanf("%d", &lowStockLimit);

    printf("Enter initial number of medicines: ");
    scanf("%d", &n);

    char (*name)[50] = malloc(n * sizeof(*name));
    int *qty = malloc(n * sizeof(int));
    float *price = malloc(n * sizeof(float));

    if (!name || !qty || !price) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\nMedicine %d\n", i + 1);
        printf("Enter Medicine Name: ");
        scanf("%s", name[i]);
        printf("Enter Quantity Available: ");
        scanf("%d", &qty[i]);
        printf("Enter Unit Price: ");
        scanf("%f", &price[i]);
    }

    do {
        printf("\nMedication Inventory Menu\n");
        printf("1. Add Medicine\n");
        printf("2. Remove Medicine\n");
        printf("3. Show Inventory Summary\n");
        printf("4. Exit and Save to File\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            n++;
            name = realloc(name, n * sizeof(*name));
            qty  = realloc(qty,  n * sizeof(int));
            price = realloc(price, n * sizeof(float));

            if (!name || !qty || !price) {
                printf("Memory reallocation failed\n");
                return 1;
            }

            printf("\nEnter Medicine Name: ");
            scanf("%s", name[n - 1]);
            printf("Enter Quantity: ");
            scanf("%d", &qty[n - 1]);
            printf("Enter Unit Price: ");
            scanf("%f", &price[n - 1]);

            printf("Medicine added successfully\n");
        }
        else if (choice == 2) {
            printf("Enter index (1 to %d) to remove: ", n);
            scanf("%d", &removeIndex);

            if (removeIndex < 1 || removeIndex > n) {
                printf("Invalid index!\n");
            }
            else {
                removeIndex--; 
                for (i = removeIndex; i < n - 1; i++) {
                    strcpy(name[i], name[i + 1]);
                    qty[i] = qty[i + 1];
                    price[i] = price[i + 1];
                }

                n--;
                name = realloc(name, n * sizeof(*name));
                qty  = realloc(qty,  n * sizeof(int));
                price = realloc(price, n * sizeof(float));

                printf("Medicine removed successfully\n");
            }
        }
        else if (choice == 3) {
            printf("\nInventory Summary\n");
            totalValue = 0;

            for (i = 0; i < n; i++) {
                float value = qty[i] * price[i];
                totalValue += value;

                printf("\nMedicine %d\n", i + 1);
                printf("Name: %s\n", name[i]);
                printf("Quantity: %d\n", qty[i]);
                printf("Unit Price: %.2f\n", price[i]);
                printf("Stock Value: %.2f\n", value);

                if (qty[i] < lowStockLimit)
                    printf("LOW STOCK ALERT\n");
            }

            printf("\nTotal Inventory Value: %.2f\n", totalValue);
        }

    } while (choice != 4);

    FILE *fp = fopen("medicine_inventory.txt", "w");
    if (!fp) {
        printf("File could not be opened\n");
        return 1;
    }

    fprintf(fp, "Medicine Inventory Report\n");
    for (i = 0; i < n; i++) {
        fprintf(fp,
                "Name: %s | Quantity: %d | Price: %.2f | Value: %.2f\n", name[i], qty[i], price[i], qty[i] * price[i]);
    }

    fprintf(fp, "\nTotal Inventory Value: %.2f\n", totalValue);
    fclose(fp);
    printf("\nInventory saved to medicine_inventory.txt successfully\n");

    free(name);
    free(qty);
    free(price);

    return 0;
} 
