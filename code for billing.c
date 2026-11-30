/*
    SMART BILLING CANTEEN SYSTEM
    This program allows the user to select food items,
    enter quantities, calculate the total bill,
    apply discounts and generate a final receipt.
*/

#include <stdio.h>
#include <string.h>

struct Item
{
    int id;
    char name[30];
    float price;
};

void displayMenu(struct Item menu[], int n)
{
    printf("\n=========================================\n");
    printf("          SMART CANTEEN MENU\n");
    printf("=========================================\n");
    printf("%-5s %-20s %-10s\n", "ID", "Item", "Price");
    printf("-----------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        printf("%-5d %-20s Rs. %.2f\n",
               menu[i].id,
               menu[i].name,
               menu[i].price);
    }

    printf("-----------------------------------------\n");
}

float calculateDiscount(float total)
{
    if (total >= 1000)
        return total * 0.10;   // 10% discount

    else if (total >= 500)
        return total * 0.05;   // 5% discount

    return 0;
}

int main()
{
    struct Item menu[] =
    {
        {1, "Burger", 80},
        {2, "Pizza", 150},
        {3, "Sandwich", 70},
        {4, "French Fries", 60},
        {5, "Momos", 80},
        {6, "Cold Coffee", 90},
        {7, "Tea", 20},
        {8, "Soft Drink", 40}
    };

    int n = sizeof(menu) / sizeof(menu[0]);

    int quantity[8] = {0};

    int choice;
    int qty;
    int payment;
    int orderNumber = 101;

    float subtotal = 0;
    float discount;
    float finalAmount;

    printf("\n=========================================\n");
    printf("       WELCOME TO SMART CANTEEN\n");
    printf("=========================================\n");

    do
    {
        displayMenu(menu, n);

        printf("\nEnter Item ID (0 to finish ordering): ");
        scanf("%d", &choice);

        if (choice == 0)
            break;

        if (choice < 1 || choice > n)
        {
            printf("\nInvalid Item ID! Please try again.\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);

        if (qty <= 0)
        {
            printf("Invalid quantity!\n");
            continue;
        }

        quantity[choice - 1] += qty;

        printf("\n%s x %d added to your cart!\n",
               menu[choice - 1].name,
               qty);

    } while (1);

    /* Calculate subtotal */

    for (int i = 0; i < n; i++)
    {
        subtotal += quantity[i] * menu[i].price;
    }

    if (subtotal == 0)
    {
        printf("\nNo items ordered.\n");
        printf("Thank you for visiting!\n");
        return 0;
    }

    /* Calculate discount */

    discount = calculateDiscount(subtotal);

    finalAmount = subtotal - discount;

    /* Payment Method */

    printf("\n=========================================\n");
    printf("          SELECT PAYMENT METHOD\n");
    printf("=========================================\n");
    printf("1. Cash\n");
    printf("2. UPI\n");
    printf("3. Card\n");

    printf("\nEnter choice: ");
    scanf("%d", &payment);

    /* Generate Bill */

    printf("\n\n");
    printf("============================================\n");
    printf("             SMART CANTEEN BILL\n");
    printf("============================================\n");

    printf("Order Number : %d\n", orderNumber);

    printf("--------------------------------------------\n");
    printf("%-18s %-5s %-8s %-8s\n",
           "Item", "Qty", "Price", "Total");

    printf("--------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        if (quantity[i] > 0)
        {
            float itemTotal = quantity[i] * menu[i].price;

            printf("%-18s %-5d %-8.2f %-8.2f\n",
                   menu[i].name,
                   quantity[i],
                   menu[i].price,
                   itemTotal);
        }
    }

    printf("--------------------------------------------\n");

    printf("Subtotal             : Rs. %.2f\n", subtotal);
    printf("Discount             : Rs. %.2f\n", discount);
    printf("--------------------------------------------\n");
    printf("FINAL AMOUNT         : Rs. %.2f\n", finalAmount);

    printf("--------------------------------------------\n");

    printf("Payment Method       : ");

    switch (payment)
    {
        case 1:
            printf("Cash\n");
            break;

        case 2:
            printf("UPI\n");
            break;

        case 3:
            printf("Card\n");
            break;

        default:
            printf("Not Specified\n");
    }

    printf("============================================\n");
    printf("        THANK YOU! VISIT AGAIN :)\n");
    printf("============================================\n");

    return 0;
}
