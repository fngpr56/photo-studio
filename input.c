#include "input.h"

#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

/* Read a complete line. */
int readLine(char prompt[], char result[], int maxLength)
{
    char buffer[INPUT_LENGTH];
    int length;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        printf("Input ended.\n");
        return CANCEL;
    }

    length = (int)strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while (ch != '\n' && ch != EOF)
                ch = getchar();

            printf("Input is too long. Try again.\n");
            return 0;
        }
    }

    if ((int)strlen(buffer) >= maxLength)
    {
        printf("Input is too long. Try again.\n");
        return 0;
    }

    strcpy(result, buffer);
    return 1;
}

/* Read a whole number. */
int readInt(char prompt[], int minimum, int maximum)
{
    char input[INPUT_LENGTH];
    int number;
    int i;
    int digits;
    int valid;

    while (1)
    {
        int result = readLine(prompt, input, INPUT_LENGTH);
        if (result == CANCEL)
            return CANCEL;
        if (!result)
            continue;

        number = 0;
        digits = 0;
        valid = 1;
        i = 0;

        while (isspace((unsigned char)input[i]))
            i++;

        while (input[i] >= '0' && input[i] <= '9')
        {
            int digit = input[i] - '0';
            if (number > (INT_MAX - digit) / 10)
            {
                valid = 0;
                break;
            }
            number = number * 10 + digit;
            digits++;
            i++;
            if (number > maximum)
            {
                valid = 0;
                break;
            }
        }

        while (isspace((unsigned char)input[i]))
            i++;

        if (valid && digits > 0 && input[i] == '\0' && number >= minimum)
            return number;

        printf("Invalid input. Enter a whole number from %d to %d.\n",
               minimum, maximum);
    }
}

/* Read euros and cents. */
double readPrice(char prompt[], double maximum)
{
    char input[INPUT_LENGTH];
    double euros;
    int cents;
    int decimals;
    int digits;
    int valid;
    int i;

    while (1)
    {
        int result = readLine(prompt, input, INPUT_LENGTH);
        if (result == CANCEL)
            return CANCEL;
        if (!result)
            continue;

        euros = 0.0;
        cents = 0;
        decimals = 0;
        digits = 0;
        valid = 1;
        i = 0;

        while (isspace((unsigned char)input[i]))
            i++;

        while (input[i] >= '0' && input[i] <= '9')
        {
            euros = euros * 10 + input[i] - '0';
            digits++;
            i++;
            if (euros > maximum)
            {
                valid = 0;
                break;
            }
        }

        if (input[i] == '.')
        {
            i++;
            while (input[i] >= '0' && input[i] <= '9')
            {
                decimals++;
                if (decimals > 2)
                {
                    valid = 0;
                    break;
                }
                cents = cents * 10 + input[i] - '0';
                i++;
            }
            if (decimals == 0)
                valid = 0;
        }

        if (decimals == 1)
            cents = cents * 10;

        while (isspace((unsigned char)input[i]))
            i++;

        euros = euros + cents / 100.0;
        if (valid && digits > 0 && input[i] == '\0' &&
            euros >= 0.01 && euros <= maximum)
        {
            return euros;
        }

        printf("Enter 0.01 to %.2f EUR, with at most 2 decimal places.\n",
               maximum);
    }
}
