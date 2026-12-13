#include "orders.h"
#include "input.h"


#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

int createArray(Studio *s)
{
    s->items = malloc(INITIAL_CAPACITY * sizeof *s->items);
    if (s->items == NULL)
        return 0;
    s->capacity = INITIAL_CAPACITY;
    s->count = s->lastId = 0;
    return 1;
}

static int growArray(Studio *s)
{
    if (s->capacity >= MAX_ORDERS)
        return 0;
    int next = s->capacity > MAX_ORDERS / 2 ? MAX_ORDERS : s->capacity * 2;
    if ((size_t)next > SIZE_MAX / sizeof *s->items)
        return 0;
    Order *temp = realloc(s->items, (size_t)next * sizeof *temp);
    if (temp == NULL)
        return 0;
    s->items = temp;
    printf("Capacity: %d -> %d\n", s->capacity, next);
    s->capacity = next;
    return 1;
}

int appendOrder(Studio *s, const Order *order)
{
    if (s->count >= MAX_ORDERS)
        return 0;
    if (s->count == s->capacity && !growArray(s))
        return 0;
    s->items[s->count++] = *order;
    if (order->id > s->lastId)
        s->lastId = order->id;
    return 1;
}

void freeMemory(Studio *s)
{
    free(s->items);
    s->items = NULL;
    s->count = s->capacity = s->lastId = 0;
}

long toCents(double amount)
{
    return (long)(amount * 100 + 0.5);
}

/* Round the price to cents. */
double calcFinalPrice(double basePrice, int express)
{
    long cents = toCents(basePrice);

    if (express == 1)
        cents = (cents * 5 + 2) / 4;

    return cents / 100.0;
}

/* Find an order. */
int findOrderIndex(const Order orders[], int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (orders[i].id == id)
            return i;
    }

    return -1;
}

int validName(const char *surname)
{
    int hasText = 0;
    if (strlen(surname) >= NAME_LENGTH || strchr(surname, ',') ||
        strchr(surname, '\r') || strchr(surname, '\n'))
        return 0;
    for (int i = 0; surname[i]; i++)
        if (!isspace((unsigned char)surname[i]))
            hasText = 1;
    return hasText;
}

/* Build a complete record before changing the collection. */
int createOrder(Studio *studio)
{
    Order newOrder = {0};
    char surname[INPUT_LENGTH];
    int service;
    int express;
    if (studio->lastId == INT_MAX || studio->count >= MAX_ORDERS)
    {
        printf("Order limit reached.\n");
        return 0;
    }
    int result = readLine("Customer surname: ", surname, INPUT_LENGTH);
    if (result == CANCEL)
        return CANCEL;
    if (!result || !validName(surname))
    {
        printf("Invalid surname. Order rejected.\n");
        return 0;
    }

    service = readInt(
        "Service (1 = printing, 2 = film developing): ", 1, 2);

    if (service == CANCEL)
        return CANCEL;
    express = readInt(
        "Order type (1 = normal, 2 = express): ", 1, 2);
    if (express == CANCEL)
        return CANCEL;

    newOrder.basePrice = readPrice("Enter base price in EUR: ", 1000000.0);

    if (newOrder.basePrice == CANCEL)
        return CANCEL;
    newOrder.id = studio->lastId + 1;
    strcpy(newOrder.surname, surname);
    newOrder.serviceType = service;
    newOrder.express = (express == 2);
    newOrder.completed = 0;
    newOrder.paid = 0;

    newOrder.finalPrice = calcFinalPrice(newOrder.basePrice, newOrder.express);

    /* Save the valid order. */
    if (!appendOrder(studio, &newOrder))
    {
        printf("Cannot grow storage. No order created.\n");
        return 0;
    }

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

    id = readInt("Enter order ID: ", 1, INT_MAX);
    if (id == CANCEL)
        return;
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

    id = readInt("Enter order ID: ", 1, INT_MAX);
    if (id == CANCEL)
        return;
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

    if (payment == CANCEL)
        return;
    long change = toCents(payment) - toCents(orders[index].finalPrice);
    if (change < 0)
    {
        printf("Insufficient payment. No data changed.\n");
        return;
    }

    printf("Change: %.2f EUR\n",
           change / 100.0);

    orders[index].paid = 1;
    printf("Payment accepted for order %d.\n", id);
}

/* Display all stored orders. */
void showAllOrders(const Order orders[], int count)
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
void searchOrder(const Order orders[], int count)
{
    int id;
    int index;

    if (count == 0)
    {
        printf("No orders available.\n");
        return;
    }

    id = readInt("Enter order ID: ", 1, INT_MAX);
    if (id == CANCEL)
        return;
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
void showSummary(const Order orders[], int count)
{
    int i;
    int completed = 0;
    int paid = 0;
    int pending;
    long long revenue = 0;

    for (i = 0; i < count; i++)
    {
        if (orders[i].completed)
            completed++;

        if (orders[i].paid)
        {
            paid++;
            revenue += toCents(orders[i].finalPrice);
        }
    }

    pending = count - completed;

    printf("\n--- PHOTO STUDIO SUMMARY ---\n");
    printf("Total orders: %d\n", count);
    printf("Completed orders: %d\n", completed);
    printf("Pending orders: %d\n", pending);
    printf("Paid orders: %d\n", paid);
    printf("Unpaid orders: %d\n", count - paid);
    printf("Revenue received: %.2f EUR\n", revenue / 100.0);
}
