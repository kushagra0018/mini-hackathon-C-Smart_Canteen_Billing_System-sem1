#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 50
#define DISCOUNT_RATE 0.10
#define GST_RATE 0.05

char items[MAX_ITEMS][40];
double prices[MAX_ITEMS];
int stock[MAX_ITEMS];
int N = 0;

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void loadMenu() {
    FILE *fp = fopen("menu.txt", "r");
    int id;
    if (fp == NULL) {
        printf("Error: menu.txt not found! Create menu.txt first.\n");
        exit(1);
    }
    N = 0;
    while (N < MAX_ITEMS && fscanf(fp, "%d %s %lf %d", &id, items[N], &prices[N], &stock[N]) == 4) {
        N++;
    }
    fclose(fp);
}

void saveMenu() {
    FILE *fp = fopen("menu.txt", "w");
    if (fp != NULL) {
        for (int i = 0; i < N; i++) {
            fprintf(fp, "%d %s %.2f %d\n", i + 1, items[i], prices[i], stock[i]);
        }
        fclose(fp);
    }
}

void showMenu() {
    printf("\n----- CANTEEN MENU -----\n");
    for (int i = 0; i < N; i++) {
        if (stock[i] == 0) {
            printf("%d. %-16s Rs. %-8.2f [OUT OF STOCK]\n", i + 1, items[i], prices[i]);
        } else {
            printf("%d. %-16s Rs. %-8.2f [Stock: %d]\n", i + 1, items[i], prices[i], stock[i]);
        }
    }
}

void updateStock() {
    int item, addQty;
    showMenu();

    printf("\nEnter item number to update stock (1-%d): ", N);
    if (scanf("%d", &item) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    if (item < 1 || item > N) {
        printf("Invalid item selection!\n");
        return;
    }

    printf("Current stock of %s: %d\n", items[item - 1], stock[item - 1]);
    printf("Enter quantity to add (or negative to reduce): ");
    if (scanf("%d", &addQty) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    if (stock[item - 1] + addQty < 0) {
        printf("Error: Stock cannot be less than 0!\n");
        return;
    }

    stock[item - 1] += addQty;
    saveMenu();
    printf("Stock updated! New stock for %s: %d\n", items[item - 1], stock[item - 1]);
}

void generateBill() {
    int qty[MAX_ITEMS];
    int itemChoice, itemQty, student;
    int hasItems = 0;
    int totalItems = 0;
    double subtotal = 0.0, discount = 0.0, afterDiscount = 0.0;
    double gst = 0.0, finalBill = 0.0;

    for (int i = 0; i < N; i++) {
        qty[i] = 0;
    }

    showMenu();

    while (1) {
        printf("\nEnter item number (1-%d, or 0 to finish): ", N);
        if (scanf("%d", &itemChoice) != 1) {
            printf("Invalid input!\n");
            clearInput();
            return;
        }
        clearInput();

        if (itemChoice == 0) {
            break;
        }

        if (itemChoice < 1 || itemChoice > N) {
            printf("Invalid item selection!\n");
            return;
        }

        int idx = itemChoice - 1;
        int remainingStock = stock[idx] - qty[idx];

        if (remainingStock <= 0) {
            printf("Sorry! %s is OUT OF STOCK. Cannot order.\n", items[idx]);
            continue;
        }

        printf("Enter quantity (1-%d available): ", remainingStock);
        if (scanf("%d", &itemQty) != 1) {
            printf("Invalid input!\n");
            clearInput();
            return;
        }
        clearInput();

        if (itemQty < 1 || itemQty > remainingStock) {
            printf("Invalid quantity! Only %d available.\n", remainingStock);
            continue;
        }

        qty[idx] += itemQty;
        hasItems = 1;
        printf("Added %d x %s.\n", itemQty, items[idx]);
    }

    if (hasItems == 0) {
        printf("No items ordered. Returning to menu.\n");
        return;
    }

    printf("Are you a student? (1=Yes, 0=No): ");
    if (scanf("%d", &student) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }
    clearInput();

    if (student != 0 && student != 1) {
        printf("Invalid student selection!\n");
        return;
    }

    printf("\n------- CANTEEN BILL RECEIPT -------\n");
    printf("%-16s %-5s %-8s %-8s\n", "Item", "Qty", "Price", "Total");
    printf("----------------------------------------\n");

    for (int i = 0; i < N; i++) {
        if (qty[i] > 0) {
            double lineTotal = qty[i] * prices[i];
            subtotal += lineTotal;
            totalItems += qty[i];
            stock[i] -= qty[i];
            printf("%-16s %-5d %-8.2f %-8.2f\n",
                   items[i], qty[i], prices[i], lineTotal);
        }
    }

    saveMenu();

    if (student == 1) {
        discount = subtotal * DISCOUNT_RATE;
    }

    afterDiscount = subtotal - discount;
    gst = afterDiscount * GST_RATE;
    finalBill = afterDiscount + gst;

    printf("----------------------------------------\n");
    printf("Total Quantity: %d\n", totalItems);
    printf("Subtotal: Rs. %.2f\n", subtotal);
    printf("Student Discount (10%%): Rs. %.2f\n", discount);
    printf("GST (5%%): Rs. %.2f\n", gst);
    printf("Final Payable Amount: Rs. %.2f\n", finalBill);

    FILE *fp = fopen("bills.txt", "a");

    if (fp != NULL) {
        fprintf(fp, "Items: %d | Subtotal: Rs. %.2f | Discount: Rs. %.2f | GST: Rs. %.2f | Final: Rs. %.2f\n",
                totalItems, subtotal, discount, gst, finalBill);
        fclose(fp);
        printf("Bill saved successfully!\n");
    } else {
        printf("Could not save billing history.\n");
    }
}

void viewHistory() {
    FILE *fp = fopen("bills.txt", "r");
    char line[200];

    if (fp == NULL) {
        printf("\nNo billing history found.\n");
        return;
    }

    printf("\n------- BILLING HISTORY -------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }

    fclose(fp);
}

int main() {
    int choice;

    loadMenu();

    do {
        printf("\n===== SMART CANTEEN BILLING SYSTEM =====\n");
        printf("1. Generate New Bill\n");
        printf("2. View Canteen Menu\n");
        printf("3. View Billing History\n");
        printf("4. Update Item Stock\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Try again.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                generateBill();
                break;

            case 2:
                showMenu();
                break;

            case 3:
                viewHistory();
                break;

            case 4:
                updateStock();
                break;

            case 5:
                printf("Thank you! Visit again!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}
