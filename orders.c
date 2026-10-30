#include "orders.h"
#include "input.h"


#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Round the price to cents. */
static double calcFinalPrice(double basePrice, int express)
{
    long cents = (long)(basePrice * 100 + 0.5);

    if (express == 1)
        cents = (cents * 5 + 2) / 4;

    return cents / 100.0;
}

/* Find an order. */
static int findOrderIndex(Order orders[], int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (orders[i].id == id)
            return i;
    }

    return -1;
}

/* Create an order. */
int createOrder(Order orders[], int count)
{
    Order newOrder = {0};
    char surname[INPUT_LENGTH];
    int service;
    int express;
    int hasText = 0;

    if (!readLine("Customer surname: ", surname, INPUT_LENGTH))
    {
        printf("Order rejected. No data changed.\n");
        return 0;
    }

    for (int i = 0; surname[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)surname[i]))
            hasText = 1;
    }

    if (!hasText || strchr(surname, ',') != NULL)
    {
        printf("Surname cannot be empty or contain commas. "
               "Order rejected.\n");
        return 0;
    }

    /* Check name length. */
    if (strlen(surname) >= NAME_LENGTH)
    {
        printf("Surname is too long. Order rejected.\n");
        return 0;
    }

    service = readInt(
        "Service (1 = printing, 2 = film developing): ", 1, 2);

    express = readInt(
        "Order type (1 = normal, 2 = express): ", 1, 2);

    newOrder.basePrice = readPrice("Enter base price in EUR: ", 1000000.0);

    newOrder.id = count + 1;
    strcpy(newOrder.surname, surname);
    newOrder.serviceType = service;
    newOrder.express = (express == 2);
    newOrder.completed = 0;
    newOrder.paid = 0;

    newOrder.finalPrice = calcFinalPrice(newOrder.basePrice, newOrder.express);

    /* Save the valid order. */
    orders[count] = newOrder;

    printf("\nOrder ID: %d\n", newOrder.id);
    printf("Customer: %s\n", newOrder.surname);
    printf("Final price: %.2f EUR\n", newOrder.finalPrice);
    return 1;
}

/* Complete an existing order. */
void completeOrder(Order orders[], int count)
{
    int id;
    int index;

    if (count == 0)
    {
        printf("No orders available.\n");
        return;
    }

    id = readInt("Enter order ID: ", 1, MAX_ORDERS);
    index = findOrderIndex(orders, count, id);

    if (index == -1)
    {
        printf("Order not found. No data changed.\n");
        return;
    }

    if (orders[index].completed)
    {
        printf("Order is already completed. No data changed.\n");
        return;
    }

    orders[index].completed = 1;
    printf("Order %d completed.\n", id);
}

/* Pay for a completed order. */
void payForOrder(Order orders[], int count)
{
    int id;
    int index;
    double payment;

    if (count == 0)
    {
        printf("No orders available.\n");
        return;
    }

    id = readInt("Enter order ID: ", 1, MAX_ORDERS);
    index = findOrderIndex(orders, count, id);

    if (index == -1)
    {
        printf("Order not found. No data changed.\n");
        return;
    }

    if (!orders[index].completed)
    {
        printf("Order must be completed before payment. "
               "No data changed.\n");
        return;
    }

    if (orders[index].paid)
    {
        printf("Order already paid. No data changed.\n");
        return;
    }

    payment = readPrice("Enter payment amount in EUR: ", 1250000.0);

    if (payment < orders[index].finalPrice)
    {
        printf("Insufficient payment. No data changed.\n");
        return;
    }

    printf("Change: %.2f EUR\n",
           payment - orders[index].finalPrice);

    orders[index].paid = 1;
    printf("Payment accepted for order %d.\n", id);
}

/* Display all stored orders. */
void showAllOrders(Order orders[], int count)
{
    int i;

    if (count == 0)
    {
        printf("No orders available.\n");
        return;
    }

    printf("\n--- ALL ORDERS ---\n");

    for (i = 0; i < count; i++)
    {
        printf("\nID: %d\n", orders[i].id);
        printf("Customer: %s\n", orders[i].surname);

        if (orders[i].serviceType == 1)
            printf("Service: Photo printing\n");
        else
            printf("Service: Film developing\n");

        printf("Type: %s\n",
               orders[i].express ? "Express" : "Normal");
        printf("Base price: %.2f EUR\n", orders[i].basePrice);
        printf("Final price: %.2f EUR\n", orders[i].finalPrice);
        printf("Status: %s\n",
               orders[i].completed ? "Completed" : "Pending");
        printf("Payment: %s\n",
               orders[i].paid ? "Paid" : "Unpaid");
    }
}

/* Search by order ID. */
void searchOrder(Order orders[], int count)
{
    int id;
    int index;

    if (count == 0)
    {
        printf("No orders available.\n");
        return;
    }

    id = readInt("Enter order ID: ", 1, MAX_ORDERS);
    index = findOrderIndex(orders, count, id);

    if (index == -1)
    {
        printf("Order not found. No data changed.\n");
        return;
    }

    printf("ID: %d\n", orders[index].id);
    printf("Customer: %s\n", orders[index].surname);
    printf("Price: %.2f EUR\n", orders[index].finalPrice);
    printf("Status: %s\n",
           orders[index].completed ? "Completed" : "Pending");
    printf("Payment: %s\n",
           orders[index].paid ? "Paid" : "Unpaid");
}

/* Calculate the summary. */
void showSummary(Order orders[], int count)
{
    int i;
    int completed = 0;
    int paid = 0;
    int pending;
    double revenue = 0.0;

    for (i = 0; i < count; i++)
    {
        if (orders[i].completed)
            completed++;

        if (orders[i].paid)
        {
            paid++;
            revenue += orders[i].finalPrice;
        }
    }

    pending = count - completed;

    printf("\n--- PHOTO STUDIO SUMMARY ---\n");
    printf("Total orders: %d\n", count);
    printf("Completed orders: %d\n", completed);
    printf("Pending orders: %d\n", pending);
    printf("Paid orders: %d\n", paid);
    printf("Unpaid orders: %d\n", count - paid);
    printf("Revenue received: %.2f EUR\n", revenue);
}
