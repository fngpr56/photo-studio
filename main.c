#include <stdio.h>

int main(void)
{
    // Variables used for the menu and orders
    int choice = -1;
    int orderType;
    int hasActiveOrder = 0;
    int completedOrders = 0;
    int inputStatus;
    double basePrice = 0.0;
    double finalPrice = 0.0;
    double payment;
    double totalRevenue = 0.0;

    // Keep showing the menu until the user chooses 0
    while (choice != 0)
    {
        printf("\n--- PHOTO STUDIO ---\n");
        printf("1. New order\n");
        printf("2. Pay for order\n");
        printf("3. Show summary\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        inputStatus = scanf("%d", &choice);
        if (inputStatus != 1)
        {
            printf("Wrong input. Use numbers only.\n");
            return 1;
        }

        switch (choice)
        {
            // Make a new order and calculate its price
            case 1:
                if (hasActiveOrder == 1)
                {
                    printf("Pay for the current order first.\n");
                    break;
                }

                printf("Enter base price: ");
                inputStatus = scanf("%lf", &basePrice);
                if (inputStatus != 1)
                {
                    printf("Wrong input. Use numbers only.\n");
                    return 1;
                }

                if (basePrice <= 0.0)
                {
                    printf("Price must be more than 0.\n");
                    break;
                }

                printf("Order type (1 = normal, 2 = express): ");
                inputStatus = scanf("%d", &orderType);
                if (inputStatus != 1)
                {
                    printf("Wrong input. Use numbers only.\n");
                    return 1;
                }

                switch (orderType)
                {
                    // Normal order has no extra charge
                    case 1:
                        finalPrice = basePrice;
                        hasActiveOrder = 1;
                        printf("Final price: %.2f EUR\n", finalPrice);
                        break;

                    // Express order costs 25 percent more
                    case 2:
                        finalPrice = basePrice * 1.25;
                        hasActiveOrder = 1;
                        printf("Express charge added: 25%%\n");
                        printf("Final price: %.2f EUR\n", finalPrice);
                        break;

                    default:
                        printf("Wrong order type. Choose 1 or 2.\n");
                        break;
                }
                break;

            // Take payment for the active order
            case 2:
                if (hasActiveOrder == 0)
                {
                    printf("There is no order to pay for.\n");
                    break;
                }

                printf("Price to pay: %.2f EUR\n", finalPrice);
                printf("Enter payment: ");
                inputStatus = scanf("%lf", &payment);
                if (inputStatus != 1)
                {
                    printf("Wrong input. Use numbers only.\n");
                    return 1;
                }

                if (payment < finalPrice)
                {
                    printf("Not enough money. The order is still active.\n");
                }
                else
                {
                    printf("Change: %.2f EUR\n", payment - finalPrice);
                    // Save the result in the summary
                    totalRevenue = totalRevenue + finalPrice;
                    completedOrders = completedOrders + 1;
                    hasActiveOrder = 0;
                    basePrice = 0.0;
                    finalPrice = 0.0;
                    printf("Order is done.\n");
                }
                break;

            // Show totals from this program run
            case 3:
                printf("\nCompleted orders: %d\n", completedOrders);
                printf("Money earned: %.2f EUR\n", totalRevenue);
                break;

            case 0:
                printf("Bye!\n");
                break;

            default:
                printf("Wrong choice. Use 0, 1, 2, or 3.\n");
                break;
        }
    }

    return 0;
}
