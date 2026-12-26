#ifndef DATA_H
#define DATA_H
#include "struct.h"

void dequeueOrder(int tableNum);

extern int tableCount;
extern int menuCount;
extern int totalRevenue;
extern int receiptNum;
extern char restaurantName[30];

extern Menu menu[MAX_MENU];
extern Table tables[MAX_TABLES];

extern OrderQueue orderQueue;

int isQueueEmpty();

#endif // DATA_H