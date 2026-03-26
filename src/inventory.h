#ifndef INVENTORY_H
#define INVENTORY_H

struct Medicine {
    int id;
    char name[50];
    int quantity;
    char expiry[20];
    char bin[10];
};

void addMedicine();
void viewMedicines();
void updateStock();
void checkAlerts();

#endif