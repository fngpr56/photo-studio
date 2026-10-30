#include <stdio.h>

#include "input.h"
#include "orders.h"


/* Main program */
int main(void)
{
    Order orders[MAX_ORDERS];

    int orderCount = 0;
    int choice = -1;

    while (choice != 0)
    {
        printf("\n--- PHOTO STUDIO ---\n");
        printf("1. Create new order\n");
        printf("2. Show all orders\n");
        printf("3. Search order by ID\n");
        printf("4. Mark order as completed\n");
        printf("5. Pay for order\n");
        printf("6. Show summary\n");
        printf("0. Exit\n");

        choice = readInt("Enter choice: ", 0, 6);

        switch (choice)
        {
            case 1:
                if (orderCount == MAX_ORDERS)
                {
                    printf("Order storage is full. No order created.\n");
                }
                else
                {
                    if (createOrder(orders, orderCount) == 1)
                    {
                        orderCount++;
                        printf("Order created successfully.\n");
                    }
                }
                break;

            case 2:
                showAllOrders(orders, orderCount);
                break;

            case 3:
                searchOrder(orders, orderCount);
                break;

            case 4:
                completeOrder(orders, orderCount);
                break;

            case 5:
                payForOrder(orders, orderCount);
                break;

            case 6:
                showSummary(orders, orderCount);
                break;

            case 0:
                printf("Goodbye!\n");
                break;
        }
    }

    return 0;
}
