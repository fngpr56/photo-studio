#include "storage.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define ROW_LENGTH 1024

static int parseUnsigned(const char *text, int limit, int *result)
{
    int value = 0;

    if (*text == '\0')
        return 0;

    for (; *text != '\0'; text++)
    {
        int digit;

        if (*text < '0' || *text > '9')
            return 0;
        digit = *text - '0';
        if (value > limit / 10 ||
            (value == limit / 10 && digit > limit % 10))
            return 0;
        value = value * 10 + digit;
    }

    *result = value;
    return 1;
}

static int parseOrder(char *row, Order *order)
{
    char *fields[8];
    char *comma;
    int baseCents;
    int finalCents;
    int i;

    fields[0] = row;
    for (i = 1; i < 8; i++)
    {
        comma = strchr(fields[i - 1], ',');
        if (comma == NULL)
            return 0;
        *comma = '\0';
        fields[i] = comma + 1;
    }
    if (strchr(fields[7], ',') != NULL)
        return 0;

    if (!parseUnsigned(fields[0], INT_MAX, &order->id) ||
        order->id == 0 ||
        strlen(fields[1]) >= sizeof order->surname ||
        !validName(fields[1]) ||
        !parseUnsigned(fields[2], 2, &order->serviceType) ||
        order->serviceType == 0 ||
        !parseUnsigned(fields[3], 1, &order->express) ||
        !parseUnsigned(fields[4], 100000000, &baseCents) ||
        baseCents == 0 ||
        !parseUnsigned(fields[5], 125000000, &finalCents) ||
        !parseUnsigned(fields[6], 1, &order->completed) ||
        !parseUnsigned(fields[7], 1, &order->paid) ||
        order->paid > order->completed)
        return 0;

    strcpy(order->surname, fields[1]);
    order->basePrice = baseCents / 100.0;
    order->finalPrice = calcFinalPrice(order->basePrice, order->express);
    return toCents(order->finalPrice) == finalCents;
}

int loadOrders(Studio *studio)
{
    FILE *file = fopen(DATA_FILE, "rb");
    size_t rowNumber = 0;
    int success = 1;

    if (file == NULL)
    {
        if (errno == ENOENT)
        {
            puts("No saved file. Starting empty.");
            return 1;
        }
        perror("Cannot open " DATA_FILE);
        return 0;
    }

    for (;;)
    {
        char row[ROW_LENGTH];
        size_t length = 0;
        int invalid = 0;
        int ch;
        Order order = {0};

        /* Even rejected rows must be consumed through their newline. */
        while ((ch = fgetc(file)) != EOF && ch != '\n')
        {
            if (ch == '\0')
                invalid = 1;
            if (length < sizeof row - 1)
                row[length++] = (char)ch;
            else
                invalid = 1;
        }

        if (ferror(file))
        {
            fprintf(stderr, "Cannot read %s.\n", DATA_FILE);
            success = 0;
            break;
        }
        if (ch == EOF && length == 0 && !invalid)
            break;

        rowNumber++;
        if (length > 0 && row[length - 1] == '\r')
            length--;
        row[length] = '\0';

        if (invalid || !parseOrder(row, &order))
        {
            fprintf(stderr, "%s: row %zu: invalid order; skipped.\n",
                    DATA_FILE, rowNumber);
            continue;
        }
        if (findOrderIndex(studio->items, studio->count, order.id) >= 0)
        {
            fprintf(stderr, "%s: row %zu: duplicate order ID; skipped.\n",
                    DATA_FILE, rowNumber);
            continue;
        }
        if (studio->count >= MAX_ORDERS || !appendOrder(studio, &order))
        {
            fprintf(stderr, "%s: row %zu: cannot append order "
                    "(capacity or allocation failure).\n", DATA_FILE, rowNumber);
            success = 0;
            break;
        }
        if (order.id > studio->lastId)
            studio->lastId = order.id;
    }

    if (fclose(file) != 0)
    {
        perror("Cannot close " DATA_FILE);
        success = 0;
    }
    if (success)
        printf("Loaded %d orders.\n", studio->count);
    return success;
}

int saveOrders(const Studio *studio)
{
    const char *temporary = DATA_FILE ".tmp";
    FILE *file = fopen(temporary, "wx");
    int success = 1;
    int i;

    if (file == NULL)
    {
        perror("Cannot create " DATA_FILE ".tmp");
        return 0;
    }

    for (i = 0; i < studio->count; i++)
    {
        const Order *order = &studio->items[i];

        if (fprintf(file, "%d,%s,%d,%d,%ld,%ld,%d,%d\n",
                    order->id, order->surname, order->serviceType,
                    order->express, (long)toCents(order->basePrice),
                    (long)toCents(order->finalPrice), order->completed,
                    order->paid) < 0)
        {
            fprintf(stderr, "Cannot write %s.\n", temporary);
            success = 0;
            break;
        }
    }

    if (fclose(file) != 0)
    {
        perror("Cannot close " DATA_FILE ".tmp");
        success = 0;
    }
    if (success && rename(temporary, DATA_FILE) != 0)
    {
        perror("Cannot replace " DATA_FILE);
        success = 0;
    }
    if (!success && remove(temporary) != 0)
        perror("Cannot remove " DATA_FILE ".tmp");
    if (success)
        printf("Saved %d orders.\n", studio->count);
    else
        fprintf(stderr, "Save failed. Previous data file unchanged.\n");

    return success;
}
