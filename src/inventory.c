#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "medicines.txt"

#define MAX_HEAP 200

struct Medicine {
    int id;
    char name[50];
    int quantity;
    char expiry[15];
    char bin[10];
    float price;

    struct Medicine *next;   

    struct Medicine *left;   
    struct Medicine *right;  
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

struct ExpiryNode {

    char name[50];

    char expiry[15];

    int quantity;
};

struct StockNode {

    char name[50];

    int quantity;
};

struct CartItem *cartHead = NULL;
struct ExpiryNode heap[MAX_HEAP];

int heapSize = 0;

struct StockNode stockHeap[MAX_HEAP];

int stockHeapSize = 0;

// ================= LOGIN =================
void loginUser(char *username, char *password) {

    FILE *fp = fopen("users.txt", "r");

    if (fp == NULL) {
        printf("fail");
        return;
    }

    char line[200];
    char stored_user[100], stored_pass[100];

    while (fgets(line, sizeof(line), fp)) {

        // read format: username,password
        if (sscanf(line, "%[^,],%s", stored_user, stored_pass) == 2) {

            // remove newline if present
            stored_pass[strcspn(stored_pass, "\n")] = 0;

            if (strcmp(username, stored_user) == 0 &&
                strcmp(password, stored_pass) == 0) {

                printf("success");
                fclose(fp);
                return;
            }
        }
    }

    fclose(fp);
    printf("fail");
}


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

//========BST=======================


struct Medicine* insertBST(struct Medicine *root, struct Medicine *newNode) {
    if (root == NULL)
        return newNode;

    if (strcasecmp(newNode->name, root->name) < 0)
        root->left = insertBST(root->left, newNode);
    else
        root->right = insertBST(root->right, newNode);

    return root;
}

struct Medicine* buildTree() {
    struct Medicine *root = NULL;
    struct Medicine *temp = head;

    while (temp != NULL) {
        struct Medicine *node = (struct Medicine*)malloc(sizeof(struct Medicine));

        // ✅ COPY ALL FIELDS
        node->id = temp->id;
        strcpy(node->name, temp->name);
        node->quantity = temp->quantity;
        strcpy(node->expiry, temp->expiry);
        strcpy(node->bin, temp->bin);
        node->price = temp->price;

        node->left = node->right = NULL;

        root = insertBST(root, node);
        temp = temp->next;
    }

    return root;
}

//=============expiry==================

int expiryValue(char *date) {

    int y, m, d;

    sscanf(date, "%d-%d-%d", &y, &m, &d);

    return y * 10000 + m * 100 + d;
}

void swap(struct ExpiryNode *a,
          struct ExpiryNode *b) {

    struct ExpiryNode temp = *a;

    *a = *b;

    *b = temp;
}

void insertHeap(char *name,
                char *expiry,
                int qty) {

    heapSize++;

    int i = heapSize;

    strcpy(heap[i].name, name);

    strcpy(heap[i].expiry, expiry);

    heap[i].quantity = qty;

    // ===== MIN HEAP =====
    while (i > 1 &&
           expiryValue(heap[i].expiry) <
           expiryValue(heap[i / 2].expiry)) {

        swap(&heap[i], &heap[i / 2]);

        i = i / 2;
    }
}

int isExpiringSoon(char *expiry) {
    struct tm exp = {0};
    struct tm today_tm = {0};

    time_t t = time(NULL);
    today_tm = *localtime(&t);

    // format: YYYY-MM-DD
    sscanf(expiry, "%d-%d-%d",
           &exp.tm_year, &exp.tm_mon, &exp.tm_mday);

    exp.tm_year -= 1900;
    exp.tm_mon -= 1;

    time_t exp_time = mktime(&exp);
    time_t today_time = mktime(&today_tm);

    double diff_days = difftime(exp_time, today_time) / (60*60*24);

    return (diff_days >= 0 && diff_days <= 30);
}

void buildExpiryHeap() {

    struct Medicine *temp = head;

    while (temp != NULL) {

        if (isExpiringSoon(temp->expiry)) {

            insertHeap(
                temp->name,
                temp->expiry,
                temp->quantity
            );
        }

        temp = temp->next;
    }
}



//=============get_alerts==============

void swapStock(struct StockNode *a,
               struct StockNode *b) {

    struct StockNode temp = *a;

    *a = *b;

    *b = temp;
}

void insertStockHeap(char *name,
                     int qty) {

    stockHeapSize++;

    int i = stockHeapSize;

    strcpy(stockHeap[i].name, name);

    stockHeap[i].quantity = qty;

    // ===== MIN HEAP =====
    while (i > 1 &&
           stockHeap[i].quantity <
           stockHeap[i / 2].quantity) {

        swapStock(
            &stockHeap[i],
            &stockHeap[i / 2]
        );

        i = i / 2;
    }
}

void buildStockHeap() {

    struct Medicine *temp = head;

    while (temp != NULL) {

        if (temp->quantity < 50) {

            insertStockHeap(
                temp->name,
                temp->quantity
            );
        }

        temp = temp->next;
    }
}



void getAlerts() {

    // ===== RESET HEAPS =====
    heapSize = 0;
    stockHeapSize = 0;

    // ===== BUILD HEAPS =====
    buildExpiryHeap();

    buildStockHeap();

    // ===== START JSON =====
    printf("{");

    // ================= EXPIRY ALERTS =================
    printf("\"expiry\":[");

    for (int i = 1; i <= heapSize; i++) {

        if (i > 1)
            printf(",");

        printf("{");

        printf("\"name\":\"%s\",",
               heap[i].name);

        printf("\"qty\":%d,",
               heap[i].quantity);

        printf("\"expiry\":\"%s\"",
               heap[i].expiry);

        printf("}");
    }

    printf("],");

    // ================= LOW STOCK ALERTS =================
    printf("\"lowstock\":[");

    for (int i = 1; i <= stockHeapSize; i++) {

        if (i > 1)
            printf(",");

        printf("{");

        printf("\"name\":\"%s\",",
               stockHeap[i].name);

        printf("\"qty\":%d",
               stockHeap[i].quantity);

        printf("}");
    }

    printf("]");

    // ===== END JSON =====
    printf("}");
}

//==============search=================

void searchBST(struct Medicine *root, char *key) {
    if (root == NULL) return;

    if (strncasecmp(root->name, key, strlen(key)) == 0) {
        printf("%d %s %d %s %s %.2f\n",
               root->id, root->name, root->quantity,
               root->expiry, root->bin, root->price);
    }

    searchBST(root->left, key);
    searchBST(root->right, key);
}

void searchMedicine(char *key) {
    struct Medicine *root = buildTree();
    searchBST(root, key);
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

//=============savecart=============

void saveCart() {
    FILE *fp = fopen("cart.txt", "w");

    struct CartItem *temp = cartHead;

    while (temp) {
        fprintf(fp, "%d %s %s %.2f %d\n",
                temp->id, temp->name,
                temp->bin, temp->price, temp->qty);
        temp = temp->next;
    }

    fclose(fp);
}

//===============ADD TO CART==================

void addToCart(int id, int qty) {

    struct Medicine *temp = head;

    while (temp != NULL) {

        if (temp->id == id) {

            if (qty > temp->quantity) {
                printf("Not enough stock");
                return;
            }

            struct CartItem *newItem =
            (struct CartItem*)malloc(sizeof(struct CartItem));

            newItem->id = temp->id;

            strcpy(newItem->name, temp->name);

            strcpy(newItem->bin, temp->bin);

            newItem->price = temp->price;

            newItem->qty = qty;

            // ===== STACK PUSH =====
            newItem->next = cartHead;

            cartHead = newItem;

            printf("Added to cart");

            return;
        }

        temp = temp->next;
    }

    printf("Medicine not found");
}
//===========loadfromcart=============

void loadCart() {
    FILE *fp = fopen("cart.txt", "r");
    if (!fp) return;

    struct CartItem *temp;

    while (1) {
        struct CartItem *newItem = malloc(sizeof(struct CartItem));

        if (fscanf(fp, "%d %s %s %f %d",
                   &newItem->id,
                   newItem->name,
                   newItem->bin,
                   &newItem->price,
                   &newItem->qty) != 5) {
            free(newItem);
            break;
        }

        newItem->next = NULL;

        newItem->next = cartHead;

        cartHead = newItem;
        }

    fclose(fp);
}

//=============getcartjson=================

void getCartJSON() {

    loadCart();

    struct CartItem *temp = cartHead;

    printf("{\"cart\":[");

    int first = 1;
    float subtotal = 0;

    while (temp) {

        if (!first)
            printf(",");

        first = 0;

        float total = temp->price * temp->qty;
        subtotal += total;

        printf("{");
        printf("\"id\":%d,", temp->id);
        printf("\"name\":\"%s\",", temp->name);
        printf("\"bin\":\"%s\",", temp->bin);
        printf("\"price\":%.2f,", temp->price);
        printf("\"qty\":%d,", temp->qty);
        printf("\"total\":%.2f", total);
        printf("}");

        temp = temp->next;
    }

    float gst = subtotal * 0.05;
    float final = subtotal + gst;

    printf("],");
    printf("\"subtotal\":%.2f,", subtotal);
    printf("\"gst\":%.2f,", gst);
    printf("\"final\":%.2f", final);
    printf("}");
}

//==============pop======================

void popCart() {

    if (cartHead == NULL)
        return;

    struct CartItem *temp = cartHead;

    cartHead = cartHead->next;

    free(temp);
}

//============clear-stack================

void clearCartStack() {

    while (cartHead != NULL) {

        popCart();
    }

    FILE *fp = fopen("cart.txt", "w");

    if (fp != NULL)
        fclose(fp);
}

//==============clear-cart===============
void clearCartFile() {

    FILE *fp = fopen("cart.txt", "w");

    if (fp != NULL) {
        fclose(fp);
    }

    printf("Cart cleared");
}

//===============gen-invoice=============

void generateInvoice(char *patient, char *doctor, char *date) {

    
    FILE *fp = fopen("invoice.txt", "w");

    struct CartItem *temp = cartHead;
    float subtotal = 0;

    fprintf(fp, "====================================================\n");
    fprintf(fp, "            PHARMACY-DIGITALISATION                 \n");
    fprintf(fp, "====================================================\n\n");

    fprintf(fp, "Patient Name : %s\n", patient);
    fprintf(fp, "Doctor Name  : %s\n", doctor);
    fprintf(fp, "Date         : %s\n", date);

    fprintf(fp, "\n----------------------------------------------------\n");
    fprintf(fp, "%-15s %-8s %-8s %-10s\n",
            "Medicine", "Qty", "Price", "Total");
    fprintf(fp, "----------------------------------------------------\n");

    while (temp) {

        float total = temp->price * temp->qty;
        subtotal += total;

        fprintf(fp, "%-15s %-8d %-8.2f %-10.2f\n",
                temp->name,
                temp->qty,
                temp->price,
                total);

        // Reduce stock
        struct Medicine *m = head;

        while (m) {

            if (m->id == temp->id) {

                if (m->quantity >= temp->qty)
                    m->quantity -= temp->qty;
                else
                    m->quantity = 0;

                break;
            }

            m = m->next;
        }

        temp = temp->next;
    }

    float gst = subtotal * 0.05;
    float final = subtotal + gst;

    fprintf(fp, "----------------------------------------------------\n");

    fprintf(fp, "%35s : %.2f\n", "Subtotal", subtotal);
    fprintf(fp, "%35s : %.2f\n", "GST (5%%)", gst);
    fprintf(fp, "%35s : %.2f\n", "Final Amount", final);

    fprintf(fp, "\n====================================================\n");
    fprintf(fp, "        Thank You for Visiting Our Pharmacy         \n");
    fprintf(fp, "====================================================\n");

    fclose(fp);

    // Save sales report
    FILE *sales = fopen("sales.txt", "a");

time_t t = time(NULL);
struct tm tm = *localtime(&t);

temp = cartHead;

while (temp) {

    float total = temp->price * temp->qty;

    fprintf(sales,
            "%04d-%02d-%02d %s %d %.2f %.2f\n",
            tm.tm_year + 1900,
            tm.tm_mon + 1,
            tm.tm_mday,
            temp->name,
            temp->qty,
            temp->price,
            total);

    temp = temp->next;
}

fclose(sales);


    saveToFile();
    clearCartStack();
    printf("Invoice Generated");
}

//============daily-report================

void generateDailyReport() {

    FILE *fp = fopen("sales.txt", "r");
    FILE *report = fopen("daily_report.txt", "w");

    if (!fp || !report) {
        printf("Error");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    char today[20];

    sprintf(today, "%04d-%02d-%02d",
            tm.tm_year + 1900,
            tm.tm_mon + 1,
            tm.tm_mday);

    char date[20], name[50];
    int qty;
    float price, total;

    float grandTotal = 0;

    fprintf(report,
    "=========== PHARMACY-DIGITALISATION ===========\n");

    fprintf(report,
    "                DAILY REPORT                   \n");

    fprintf(report,
    "Date : %s\n\n", today);

    fprintf(report,
    "%-15s %-10s %-10s %-10s\n",
    "Medicine", "Qty", "Price", "Total");

    fprintf(report,
    "------------------------------------------------\n");

    while (fscanf(fp, "%s %s %d %f %f",
                  date, name, &qty, &price, &total) == 5) {

        if (strcmp(date, today) == 0) {

            fprintf(report,
            "%-15s %-10d %-10.2f %-10.2f\n",
            name, qty, price, total);

            grandTotal += total;
        }
    }

    fprintf(report,
    "\nGrand Total : %.2f\n",
    grandTotal);

    fclose(fp);
    fclose(report);

    printf("Daily Report Generated");
}

//============weekly-report==============

void generateWeeklyReport() {

    FILE *fp = fopen("sales.txt", "r");
    FILE *report = fopen("weekly_report.txt", "w");

    if (!fp || !report) {
        printf("Error");
        return;
    }

    time_t t = time(NULL);
    struct tm today = *localtime(&t);

    char date[20], name[50];
    int qty;
    float price, total;

    float grandTotal = 0;

    fprintf(report,
    "=========== PHARMACY-DIGITALISATION ===========\n");

    fprintf(report,
    "               WEEKLY REPORT                   \n\n");

    fprintf(report,
    "%-15s %-10s %-10s %-10s %-12s\n",
    "Medicine", "Qty", "Price", "Total", "Date");

    fprintf(report,
    "----------------------------------------------------------\n");

    while (fscanf(fp,
              "%19s %49s %d %f %f",
              date,
              name,
              &qty,
              &price,
              &total) == 5) {

        int y, m, d;

        sscanf(date, "%d-%d-%d", &y, &m, &d);

        struct tm saleDate = {0};

        saleDate.tm_year = y - 1900;
        saleDate.tm_mon = m - 1;
        saleDate.tm_mday = d;

        time_t saleTime = mktime(&saleDate);

        double diff =
        difftime(t, saleTime) / (60 * 60 * 24);

        if (diff >= 0 && diff <= 7) {

            fprintf(report,
            "%-15s %-10d %-10.2f %-10.2f %-12s\n",
            name, qty, price, total, date);

            grandTotal += total;
        }
    }

    fprintf(report,
    "\nGrand Total : %.2f\n",
    grandTotal);

    fclose(fp);
    fclose(report);

    printf("Weekly Report Generated");
    
}

//==========monthly-report================

void generateMonthlyReport() {

    FILE *fp = fopen("sales.txt", "r");
    FILE *report = fopen("monthly_report.txt", "w");

    if (!fp || !report) {
        printf("Error");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    int currentMonth = tm.tm_mon + 1;
    int currentYear = tm.tm_year + 1900;

    char date[20], name[50];
    int qty;
    float price, total;

    float grandTotal = 0;

    fprintf(report,
    "=========== PHARMACY-DIGITALISATION ===========\n");

    fprintf(report,
    "               MONTHLY REPORT                  \n\n");

    fprintf(report,
    "%-15s %-10s %-10s %-10s %-12s\n",
    "Medicine", "Qty", "Price", "Total", "Date");

    fprintf(report,
    "----------------------------------------------------------\n");

    while (fscanf(fp,
              "%19s %49s %d %f %f",
              date,
              name,
              &qty,
              &price,
              &total) == 5)
        {
        int y, m, d;

        sscanf(date, "%d-%d-%d", &y, &m, &d);

        if (m == currentMonth && y == currentYear) {

            fprintf(report,
            "%-15s %-10d %-10.2f %-10.2f %-12s\n",
            name, qty, price, total, date);

            grandTotal += total;
        }
    }

    fprintf(report,
    "\nGrand Total : %.2f\n",
    grandTotal);

    fclose(fp);
    fclose(report);

    printf("Monthly Report Generated");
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
        return 0;
    }

    else if (strcmp(argv[1], "addcart") == 0) {
        loadCart();
        addToCart(atoi(argv[2]), atoi(argv[3]));
        saveCart();
        return 0;
    }

    else if (strcmp(argv[1], "invoice") == 0) {
        loadCart();
        generateInvoice(argv[2], argv[3], argv[4]);
        return 0;
    }

    else if (strcmp(argv[1], "alerts") == 0) {
    getAlerts();
    return 0;
    }

    else if (strcmp(argv[1], "login") == 0) {
    loginUser(argv[2], argv[3]);
    return 0;
    }

    else if (strcmp(argv[1], "getcart") == 0) {
    getCartJSON();
    return 0;
}

    else if (strcmp(argv[1], "clearcart") == 0) {
        clearCartFile();
        return 0;
    }

    else if (strcmp(argv[1], "dailyreport") == 0) {
    generateDailyReport();
    return 0;
}

else if (strcmp(argv[1], "weeklyreport") == 0) {
    generateWeeklyReport();
    return 0;
}

else if (strcmp(argv[1], "monthlyreport") == 0) {
    generateMonthlyReport();
    return 0;
}
}
    return 0;
}