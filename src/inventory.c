#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "medicines.txt"

struct Medicine {
    int id;
    char name[50];
    int quantity;
    char expiry[15];
    char bin[10];
    float price;
};

void addMedicine() {
    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    struct Medicine m;

    printf("Enter ID: ");
    scanf("%d", &m.id);

    printf("Enter Name: ");
    scanf("%s", m.name);

    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);

    printf("Enter Expiry Date (YYYY-MM-DD): ");
    scanf("%s", m.expiry);

    printf("Enter Bin Location: ");
    scanf("%s", m.bin);

    printf("Enter the price of the medicine: ");
    scanf("%f", &m.price);

    fprintf(fp, "%d %s %d %s %s %f\n",
            m.id, m.name, m.quantity, m.expiry, m.bin, m.price);

    fclose(fp);

    printf("Medicine added successfully\n");
}

void viewMedicines() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No data found\n");
        return;
    }

    struct Medicine m;

    printf("\nMedicine List\n");

    while (fscanf(fp, "%d %s %d %s %s %f",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin, &m.price) == 6) {

        printf("ID: %d Name: %s Quantity: %d Expiry: %s Bin: %s Price: %f\n",
               m.id, m.name, m.quantity, m.expiry, m.bin, m.price);
    }

    fclose(fp);
}

void updateStock() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file\n");
        return;
    }

    int id, newQty;
    struct Medicine m;
    int found = 0;

    printf("Enter Medicine ID to update: ");
    scanf("%d", &id);

    printf("Enter new quantity: ");
    scanf("%d", &newQty);

    while (fscanf(fp, "%d %s %d %s %s %f",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin, &m.price) == 6) {

        if (m.id == id) {
            m.quantity = newQty;
            found = 1;
        }

        fprintf(temp, "%d %s %d %s %s %f\n",
                m.id, m.name, m.quantity, m.expiry, m.bin, m.price);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("Stock updated successfully\n");
    else
        printf("Medicine not found\n");
}

void checkAlerts() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("No data found\n");
        return;
    }

    struct Medicine m;
    int found = 0;

    printf("\nLow Stock Alerts\n");

    while (fscanf(fp, "%d %s %d %s %s %f",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin, &m.price) == 6) {

        if (m.quantity < 10) {
            printf("Low stock: %s Quantity: %d\n", m.name, m.quantity);
            found = 1;
        }
    }

    if (!found)
        printf("No low stock medicines\n");

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\nMedicine Inventory\n");
        printf("1 Add Medicine\n");
        printf("2 View Medicines\n");
        printf("3 Update Stock\n");
        printf("4 Check Alerts\n");
        printf("5 Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine();
                break;
            case 2:
                viewMedicines();
                break;
            case 3:
                updateStock();
                break;
            case 4:
                checkAlerts();
                break;
            case 5:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}