#ifndef ORDERS_H
#define ORDERS_H

#define MAX_ORDERS 100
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


int createOrder(Order orders[], int count);
void completeOrder(Order orders[], int count);
void payForOrder(Order orders[], int count);
void showAllOrders(Order orders[], int count);
void searchOrder(Order orders[], int count);
void showSummary(Order orders[], int count);

#endif
