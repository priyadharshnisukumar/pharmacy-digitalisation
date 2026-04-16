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
    struct Medicine *next;
};

struct Medicine *head = NULL;

struct CartItem {
    int id;
    char name[50];
    char bin[10];
    float price;
    int qty;
    struct CartItem *next;
};

struct CartItem *cartHead = NULL;

// ================= LOAD FROM FILE =================
void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) return;

    struct Medicine *temp, *newNode;

    while (1) {
        newNode = (struct Medicine*)malloc(sizeof(struct Medicine));

        if (fscanf(fp, "%d %s %d %s %s %f",
                   &newNode->id,
                   newNode->name,
                   &newNode->quantity,
                   newNode->expiry,
                   newNode->bin,
                   &newNode->price) != 6) {
            free(newNode);
            break;
        }

        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            temp = head;
            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }
    }

    fclose(fp);
}


// ================= SAVE TO FILE =================
void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error saving file\n");
        return;
    }

    struct Medicine *temp = head;

    while (temp != NULL) {
        fprintf(fp, "%d %s %d %s %s %f\n",
                temp->id,
                temp->name,
                temp->quantity,
                temp->expiry,
                temp->bin,
                temp->price);

        temp = temp->next;
    }

    fclose(fp);
}


// ================= ADD =================
void addMedicine() {
    struct Medicine *newNode = (struct Medicine*)malloc(sizeof(struct Medicine));

    printf("Enter ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Name: ");
    scanf("%s", newNode->name);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    printf("Enter Expiry: ");
    scanf("%s", newNode->expiry);

    printf("Enter Bin: ");
    scanf("%s", newNode->bin);

    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Medicine *temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Medicine added successfully\n");
}




// ================= VIEW =================
void viewMedicines() {
    struct Medicine *temp = head;

    if (temp == NULL) {
        printf("No data found\n");
        return;
    }

    printf("\nMedicine List\n");

    while (temp != NULL) {
        printf("ID: %d Name: %s Quantity: %d Expiry: %s Bin: %s Price: %f\n",
               temp->id,
               temp->name,
               temp->quantity,
               temp->expiry,
               temp->bin,
               temp->price);

        temp = temp->next;
    }
}


// ================= UPDATE =================
void updateStock() {
    int id, newQty;
    int found = 0;

    printf("Enter Medicine ID: ");
    scanf("%d", &id);

    printf("Enter New Quantity: ");
    scanf("%d", &newQty);

    struct Medicine *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            temp->quantity = newQty;
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (found)
        printf("Stock updated successfully\n");
    else
        printf("Medicine not found\n");
}


// ================= ALERT =================
void checkAlerts() {
    struct Medicine *temp = head;
    int found = 0;

    printf("\nLow Stock Alerts\n");

    while (temp != NULL) {
        if (temp->quantity < 10) {
            printf("Low stock: %s Quantity: %d\n",
                   temp->name,
                   temp->quantity);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found)
        printf("No low stock medicines\n");
}


// ================= ARGUMENT ADD =================
void addFromArgs(char *argv[]) {
    struct Medicine *newNode = (struct Medicine*)malloc(sizeof(struct Medicine));

    newNode->id = atoi(argv[2]);
    strcpy(newNode->name, argv[3]);
    newNode->quantity = atoi(argv[4]);
    strcpy(newNode->expiry, argv[5]);
    strcpy(newNode->bin, argv[6]);
    newNode->price = atof(argv[7]);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Medicine *temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    saveToFile(); // persist immediately for Flask
    printf("Medicine Added Successfully");
}


// ================= ARGUMENT UPDATE =================
void updateFromArgs(char *argv[]) {
    int id = atoi(argv[2]);
    int newQty = atoi(argv[3]);

    struct Medicine *temp = head;
    int found = 0;

    while (temp != NULL) {
        if (temp->id == id) {
            temp->quantity = newQty;
            found = 1;
            break;
        }
        temp = temp->next;
    }

    saveToFile(); // persist immediately for Flask

    if (found)
        printf("Stock Updated Successfully");
    else
        printf("Medicine Not Found");
}

//=============SEARCH MEDICINE=============
void searchMedicine(char *query) {
    struct Medicine *temp = head;

    while (temp != NULL) {
        if (strstr(temp->name, query) != NULL) {
            printf("%d %s %d %s %s %f\n",
                temp->id,
                temp->name,
                temp->quantity,
                temp->expiry,
                temp->bin,
                temp->price);
        }
        temp = temp->next;
    }
}

//=============ADD TO CART=================
void addToCart(int id, int qty) {
    struct Medicine *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {

            struct CartItem *newItem = malloc(sizeof(struct CartItem));

            newItem->id = temp->id;
            strcpy(newItem->name, temp->name);
            strcpy(newItem->bin, temp->bin);
            newItem->price = temp->price;
            newItem->qty = qty;
            newItem->next = cartHead;

            cartHead = newItem;

            printf("Added to cart\n");
            return;
        }
        temp = temp->next;
    }

    printf("Medicine not found\n");
}


//===============CHANGE QUANTITY===========
void changeQty(int id, int delta) {
    struct CartItem *temp = cartHead;

    while (temp != NULL) {
        if (temp->id == id) {
            temp->qty += delta;
            if (temp->qty < 1) temp->qty = 1;
            return;
        }
        temp = temp->next;
    }
}

//========REMOVE ITEM=====================
void removeItem(int id) {
    struct CartItem *temp = cartHead;
    struct CartItem *prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL)
                cartHead = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

//============CALCULATE BILL==============
float calculateTotal(float *gst) {
    struct CartItem *temp = cartHead;
    float subtotal = 0;

    while (temp != NULL) {
        subtotal += temp->price * temp->qty;
        temp = temp->next;
    }

    *gst = subtotal * 0.05;
    return subtotal + *gst;
}

//==============GENERATE INVOICE===========
void generateInvoice(char *patient, char *doctor, char *date) {
    FILE *fp = fopen("invoice.txt", "w");

    if (fp == NULL) {
        printf("Error creating invoice file\n");
        return;
    }

    struct CartItem *temp = cartHead;
    float subtotal = 0, gst, total;

    fprintf(fp, "===== INVOICE =====\n");
    fprintf(fp, "Patient: %s\nDoctor: %s\nDate: %s\n\n", patient, doctor, date);

    int i = 1;

    while (temp != NULL) {
        float amt = temp->price * temp->qty;
        subtotal += amt;

        fprintf(fp, "%d. %s | Qty: %d | Price: %.2f | Total: %.2f\n",
                i++, temp->name, temp->qty, temp->price, amt);

        temp = temp->next;
    }

    gst = subtotal * 0.05;
    total = subtotal + gst;

    fprintf(fp, "\nSubtotal: %.2f\n", subtotal);
    fprintf(fp, "GST: %.2f\n", gst);
    fprintf(fp, "Total: %.2f\n", total);

    fclose(fp);

    printf("Invoice Generated Successfully");
}

// ================= MAIN =================
int main(int argc, char *argv[]) {

    loadFromFile();

    // ===== Flask Mode =====
    if (argc > 1) {

        if (strcmp(argv[1], "add") == 0) {
            addFromArgs(argv);
            return 0;
        }

        else if (strcmp(argv[1], "update") == 0) {
            updateFromArgs(argv);
            return 0;
        }

        else if (strcmp(argv[1], "search") == 0) {
        searchMedicine(argv[2]);
        }
        else if (strcmp(argv[1], "addcart") == 0) {
            addToCart(atoi(argv[2]), atoi(argv[3]));
        }
        else if (strcmp(argv[1], "invoice") == 0) {
            generateInvoice(argv[2], argv[3], argv[4]);
        }
        }

    // ===== CLI Mode =====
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
                saveToFile(); // SAVE ON EXIT
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}