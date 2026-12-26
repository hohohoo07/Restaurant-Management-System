#ifndef st
#define st

#define MAX_TABLES 20
#define MAX_MENU 10
#define MAX_ORDERS 100 

typedef struct {
    char name[20];
    int price;
	int soldCount;
}Menu;

typedef struct {
    int guestCount;
    int orderedMenu[MAX_MENU];
    int hasOrdered;
    int totalCost;
}Table;

typedef struct {
    int tableNum;
    int menuIndex;
    int quantity;
    long long timestamp;
} Order;

typedef struct {
    Order orders[MAX_ORDERS];
    int front;
    int rear;
} OrderQueue;

#endif

