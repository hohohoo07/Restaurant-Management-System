#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <WaaSApi.h>
#include "Data.h"
extern Menu menu[];
extern void generateReceipt(int tableNum);
void checkout() {
    int tableNum;
    printf("퇴장할 테이블 번호를 입력하세요: ");
    scanf("%d", &tableNum);
    if (tableNum <= 0 || tableNum > tableCount || tables[tableNum - 1].guestCount == 0) {
        printf("손님이 없는 테이블입니다.\n");
        return;
    }

    generateReceipt(tableNum - 1); //잘못된 위치에서 호출

    printf("%d번 테이블", tableNum, tables[tableNum - 1]);

    printf("총 계산 금액: %d원\n", tables[tableNum - 1].totalCost);
    Sleep(3000);
    for (int i = 0; i < menuCount; i++) {
        menu[i].soldCount += tables[tableNum - 1].orderedMenu[i];
    }

    totalRevenue += tables[tableNum - 1].totalCost;
    memset(&tables[tableNum - 1], 0, sizeof(Table));
    printf("테이블 %d이 초기화되었습니다.\n", tableNum);
}
