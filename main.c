#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "orders.h"
#include "storage.h"

int main(void)
{
    Studio studio = {0};
    if (!createArray(&studio))
    {
        fprintf(stderr, "Allocation failed.\n");
        return EXIT_FAILURE;
    }
    if (!loadOrders(&studio))
    {
        fprintf(stderr, "Load failed. Original file left untouched.\n");
        freeMemory(&studio);
        return EXIT_FAILURE;
    }

    while (!feof(stdin) && !ferror(stdin))
    {
        printf("\n--- PHOTO STUDIO ---\n"
               "1. Create new order\n2. Show all orders\n3. Search order by ID\n"
               "4. Mark order as completed\n5. Pay for order\n6. Show summary\n"
               "7. Save now\n0. Exit\n");
        int choice = readInt("Enter choice: ", 0, 7);
        if (choice == CANCEL || choice == 0)
            break;
        switch (choice)
        {
            case 1: createOrder(&studio); break;
            case 2: showAllOrders(studio.items, studio.count); break;
            case 3: searchOrder(studio.items, studio.count); break;
            case 4: completeOrder(studio.items, studio.count); break;
            case 5: payForOrder(studio.items, studio.count); break;
            case 6: showSummary(studio.items, studio.count); break;
            case 7: saveOrders(&studio); break;
        }
    }

    int status = EXIT_SUCCESS;
    while (!saveOrders(&studio))
    {
        int action = readInt(
            "1 = retry, 2 = exit without saving, 3 = review orders: ", 1, 3);
        if (action == 2 || action == CANCEL)
        {
            fprintf(stderr, "Exiting without saving.\n");
            status = EXIT_FAILURE;
            break;
        }
        if (action == 3)
            showAllOrders(studio.items, studio.count);
    }
    freeMemory(&studio);
    return status;
}
