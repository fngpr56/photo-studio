#ifndef STORAGE_H
#define STORAGE_H

#include "orders.h"

#ifndef DATA_FILE
#define DATA_FILE "orders.csv"
#endif

int loadOrders(Studio *studio);
int saveOrders(const Studio *studio);

#endif
