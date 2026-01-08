#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct MenuItem {
    int itemID;
    char itemName[50];
    char category[30];
    float price;
};


struct Order {
    int orderID;
    int tableNumber;
    int itemID;
    int quantity;
    float total;
};

struct MenuItem menu[10] = {
    {1, "Veg_Soup", "Starter", 120},
    {2, "Paneer_Tikka", "Starter", 220},
    {3, "Veg_Biryani", "Main", 240},
    {4, "Paneer_Butter_Masala", "Main", 260},
    {5, "Dal_Makhani", "Main", 210},
    {6, "Butter_Naan", "Main", 40},
    {7, "Gulab_Jamun", "Dessert", 90},
    {8, "Ice_Cream", "Dessert", 110},
    {9, "Cold_Drink", "Beverage", 60},
    {10,"Tea", "Beverage", 40}
};


void displayMenu();
void takeOrder();
void generateBill();


int main() {
    int choice;

    do {
        printf("\n====== RESTAURANT BILLING SYSTEM ======\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Generate Bill\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            displayMenu();
        else if (choice == 2)
            takeOrder();
        else if (choice == 3)
            generateBill();
        else if (choice == 0)
            printf("Program exited successfully.\n");
        else
            printf("Invalid choice!\n");

    } while (choice != 0);   
    return 0;
}


void displayMenu() {
    int i;
    printf("\n--------- MENU ---------\n");
    printf("ID   Item Name                 Price\n");
    for (i = 0; i < 10; i++) {
        printf("%d    %-22s %.2f\n",
               menu[i].itemID,
               menu[i].itemName,
               menu[i].price);
    }
}


void takeOrder() {
    FILE *fp;
    struct Order o;
    int i;
    o.total = 0;

    fp = fopen("orders.txt", "a");

    printf("\nEnter Order ID: ");
    scanf("%d", &o.orderID);

    printf("Enter Table Number: ");
    scanf("%d", &o.tableNumber);

    printf("Enter Item ID: ");
    scanf("%d", &o.itemID);

    printf("Enter Quantity: ");
    scanf("%d", &o.quantity);

    for (i = 0; i < 10; i++) {
        if (menu[i].itemID == o.itemID) {
            o.total = menu[i].price * o.quantity;
        }
    }

    if (o.total == 0) {
        printf("Invalid Item ID! Order not saved.\n");
        fclose(fp);
        return;
    }

    fprintf(fp, "%d %d %d %d %.2f\n",
            o.orderID,
            o.tableNumber,
            o.itemID,
            o.quantity,
            o.total);

    fclose(fp);
    printf("Order added successfully!\n");
}


void generateBill() {
    FILE *fp;
    struct Order o;
    int tableNo, tempTable;
    float subtotal = 0, cgst, sgst, serviceCharge, grandTotal;

    printf("\nEnter Table Number for Billing: ");
    scanf("%d", &tableNo);

    fp = fopen("orders.txt", "r");
    if (fp == NULL) {
        printf("No orders found.\n");
        return;
    }

    while (fscanf(fp, "%d %d %d %d %f",
                  &o.orderID,
                  &tempTable,
                  &o.itemID,
                  &o.quantity,
                  &o.total) != EOF) {

        if (tempTable == tableNo) {
            subtotal += o.total;
        }
    }
    fclose(fp);

    if (subtotal == 0) {
        printf("No order for this table.\n");
        return;
    }

    cgst = subtotal * 0.025;
    sgst = subtotal * 0.025;
    serviceCharge = subtotal * 0.05;
    grandTotal = subtotal + cgst + sgst + serviceCharge;

    printf("\n========= BILL =========\n");
    printf("Subtotal        : %.2f\n", subtotal);
    printf("CGST (2.5%%)     : %.2f\n", cgst);
    printf("SGST (2.5%%)     : %.2f\n", sgst);
    printf("Service Charge  : %.2f\n", serviceCharge);
    printf("------------------------\n");
    printf("Grand Total     : %.2f\n", grandTotal);
    printf("========================\n");
}

int main() {
    int choice;

    do {
        printf("\n====== RESTAURANT BILLING SYSTEM ======\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Generate Bill\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            displayMenu();
        else if (choice == 2)
            takeOrder();
        else if (choice == 3)
            generateBill();
        else if (choice == 0)
            printf("Program exited successfully.\n");
        else
            printf("Invalid choice!\n");

    } while (choice != 0);  
    return 0;
}