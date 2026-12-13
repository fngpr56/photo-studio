#ifndef INPUT_H
#define INPUT_H

#define INPUT_LENGTH 100
#define CANCEL -1

int readLine(char prompt[], char result[], int maxLength);
int readInt(char prompt[], int minimum, int maximum);
double readPrice(char prompt[], double maximum);

#endif
