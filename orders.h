#ifndef ORDERS_H
#define ORDERS_H

#define MAX_ORDERS 100
#define INITIAL_CAPACITY 2
#define NAME_LENGTH 50

typedef struct
{
    int id;
    char surname[NAME_LENGTH];
    int serviceType;       /* 1 = printing, 2 = film developing */
    int express;           /* 0 = normal, 1 = express */
    double basePrice;
    double finalPrice;
    int completed;         /* 0 = pending, 1 = completed */
    int paid;              /* 0 = unpaid, 1 = paid */
} Order;


typedef struct
{
    Order *items;
    int count;
    int capacity;
    int lastId;
} Studio;

int createArray(Studio *studio);
int appendOrder(Studio *studio, const Order *order);
void freeMemory(Studio *studio);
long toCents(double amount);
double calcFinalPrice(double basePrice, int express);
int findOrderIndex(const Order orders[], int count, int id);
int validName(const char *surname);
int createOrder(Studio *studio);
void completeOrder(Order orders[], int count);
void payForOrder(Order orders[], int count);
void showAllOrders(const Order orders[], int count);
void searchOrder(const Order orders[], int count);
void showSummary(const Order orders[], int count);

#endif
