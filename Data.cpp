#include "Data.h"

int tableCount = 10;
int menuCount = 5;
int totalRevenue = 0;
int receiptNum = 0;
char restaurantName[30] = "My Restaurant";

Menu menu[MAX_MENU];
Table tables[MAX_TABLES];
OrderQueue orderQueue = { {0}, 0, 0 }; // 지정 이니셜라이저 제거 후 일반 초기화
