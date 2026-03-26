#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "inventory.h"

#define FILE_NAME "../data/medicines.txt"

// ➕ Add Medicine
void addMedicine() {
    FILE *fp = fopen(FILE_NAME, "a");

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

    fprintf(fp, "%d %s %d %s %s\n",
            m.id, m.name, m.quantity, m.expiry, m.bin);

    fclose(fp);

    printf("Medicine added successfully!\n");
}

// 📋 View Medicines
void viewMedicines() {
    FILE *fp = fopen(FILE_NAME, "r");

    struct Medicine m;

    printf("\n--- Medicine List ---\n");

    while (fscanf(fp, "%d %s %d %s %s",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin) != EOF) {

        printf("ID: %d | Name: %s | Qty: %d | Exp: %s | Bin: %s\n",
               m.id, m.name, m.quantity, m.expiry, m.bin);
    }

    fclose(fp);
}

// 🔄 Update Stock
void updateStock() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("../data/temp.txt", "w");

    int id, newQty;
    struct Medicine m;
    int found = 0;

    printf("Enter Medicine ID to update: ");
    scanf("%d", &id);

    printf("Enter new quantity: ");
    scanf("%d", &newQty);

    while (fscanf(fp, "%d %s %d %s %s",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin) != EOF) {

        if (m.id == id) {
            m.quantity = newQty;
            found = 1;
        }

        fprintf(temp, "%d %s %d %s %s\n",
                m.id, m.name, m.quantity, m.expiry, m.bin);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("../data/temp.txt", FILE_NAME);

    if (found)
        printf("Stock updated successfully!\n");
    else
        printf("Medicine not found!\n");
}

// ⚠️ Alerts (Low stock)
void checkAlerts() {
    FILE *fp = fopen(FILE_NAME, "r");

    struct Medicine m;

    printf("\n--- Alerts ---\n");

    while (fscanf(fp, "%d %s %d %s %s",
                  &m.id, m.name, &m.quantity, m.expiry, m.bin) != EOF) {

        if (m.quantity < 10) {
            printf("LOW STOCK: %s (Qty: %d)\n", m.name, m.quantity);
        }
    }

    fclose(fp);
}