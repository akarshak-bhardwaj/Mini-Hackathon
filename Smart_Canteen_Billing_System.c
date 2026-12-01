#include <stdio.h>

#define ITEMS 8

void displayMenu(char items[][20], int prices[], int n)
{
    int i;

    printf("\n----------- CANTEEN MENU -----------\n");
    printf("No.  Item                 Price\n");

    for (i = 0; i < n; i++)
    {
        printf("%-4d %-20s Rs.%d\n", i + 1, items[i], prices[i]);
    }

    printf("------------------------------------\n");
}

void addItem(int *quantity, int itemNo, int count)
{
    *(quantity + itemNo) = *(quantity + itemNo) + count;
}

int calculateTotal(int quantity[], int prices[], int n)
{
    int i;
    int total = 0;

    for (i = 0; i < n; i++)
    {
        total = total + quantity[i] * prices[i];
    }

    return total;
}

void printBill(char items[][20], int prices[], int quantity[], int n)
{
    int i;
    int amount;
    int subtotal = 0;
    float gst;
    float grandTotal;

    printf("\n=============== FINAL BILL ===============\n");
    printf("%-20s %-8s %-8s %-8s\n", "Item", "Price", "Qty", "Amount");

    for (i = 0; i < n; i++)
    {
        if (quantity[i] > 0)
        {
            amount = prices[i] * quantity[i];
            printf("%-20s %-8d %-8d %-8d\n",
                   items[i], prices[i], quantity[i], amount);
            subtotal = subtotal + amount;
        }
    }

    gst = subtotal * 0.05f;
    grandTotal = subtotal + gst;

    printf("------------------------------------------\n");
    printf("Subtotal : Rs.%d\n", subtotal);
    printf("GST (5%%) : Rs.%.2f\n", gst);
    printf("Grand Total: Rs.%.2f\n", grandTotal);
    printf("==========================================\n");
}

int main()
{
    char items[ITEMS][20] = {
        "Tea", "Coffee", "Samosa", "Sandwich",
        "Burger", "Cold Drink", "Maggi", "Dosa"};

    int prices[ITEMS] = {10, 20, 15, 40, 60, 25, 35, 50};
    int quantity[ITEMS] = {0};

    int choice;
    int itemNo;
    int count;
    int totalItems;
    int subtotal;
    int running = 1;

    printf("========================================\n");
    printf("       SMART CANTEEN BILLING SYSTEM\n");
    printf("========================================\n");

    while (running == 1)
    {
        printf("\n1. Show Menu\n");
        printf("2. Add Item to Order\n");
        printf("3. View Current Total\n");
        printf("4. Generate Final Bill\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            displayMenu(items, prices, ITEMS);
            break;

        case 2:
            displayMenu(items, prices, ITEMS);

            printf("Enter item number: ");
            scanf("%d", &itemNo);

            if (itemNo < 1 || itemNo > ITEMS)
            {
                printf("Invalid item number. Please try again.\n");
                break;
            }

            printf("Enter quantity: ");
            scanf("%d", &count);

            if (count <= 0)
            {
                printf("Quantity must be greater than zero.\n");
                break;
            }

            addItem(quantity, itemNo - 1, count);
            printf("Item added to your order.\n");
            break;

        case 3:
            totalItems = 0;

            for (int i = 0; i < ITEMS; i++)
            {
                totalItems = totalItems + quantity[i];
            }

            subtotal = calculateTotal(quantity, prices, ITEMS);

            printf("Total quantity of items: %d\n", totalItems);
            printf("Current subtotal: Rs.%d\n", subtotal);
            break;

        case 4:
            subtotal = calculateTotal(quantity, prices, ITEMS);

            if (subtotal == 0)
            {
                printf("Your order is empty. Add items first.\n");
            }
            else
            {
                printBill(items, prices, quantity, ITEMS);
                running = 0;
            }
            break;

        case 5:
            printf("Thank you for visiting the canteen!\n");
            running = 0;
            break;

        default:
            printf("Invalid choice. Select from 1 to 5.\n");
        }
    }

    return 0;
}
