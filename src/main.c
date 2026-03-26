#include <stdio.h>
#include "inventory.h"

int main() {
    int choice;

    while (1) {
        printf("\n--- Pharmacy Inventory ---\n");
        printf("1. Add Medicine\n");
        printf("2. View Medicines\n");
        printf("3. Update Stock\n");
        printf("4. Check Alerts\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMedicine(); break;
            case 2: viewMedicines(); break;
            case 3: updateStock(); break;
            case 4: checkAlerts(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}