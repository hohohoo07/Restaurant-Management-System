#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include "Data.h"
#include "struct.h"
#include <stdio.h>
#include <time.h>


extern void bufClear();

long long getCurrentTimestamp() {
    SYSTEMTIME systemTime;
    GetSystemTime(&systemTime);
    return (long long)systemTime.wSecond * 1000 + systemTime.wMilliseconds;
}

void enqueueOrder(int tableNum, int menuIndex, int quantity) {
    OrderQueue* q = &orderQueue;
    if ((q->rear + 1) % MAX_ORDERS == q->front) {
        printf("주문 대기열이 가득 찼습니다.\n");
        return;
    }
    q->orders[q->rear].tableNum = tableNum;
    q->orders[q->rear].menuIndex = menuIndex;
    q->orders[q->rear].quantity = quantity;
    q->rear = (q->rear + 1) % MAX_ORDERS;
}

int isQueueEmpty() {
    return orderQueue.front == orderQueue.rear;
}

void dequeueOrder(int tableNum) {
    OrderQueue* q = &orderQueue;
    int count = (q->rear - q->front + MAX_ORDERS) % MAX_ORDERS;
    int minIndex = -1;
    long long minTimestamp = LLONG_MAX;

    // 큐에서 해당 테이블의 가장 오래된 주문 찾기
    for (int i = 0; i < count; i++) {
        int index = (q->front + i) % MAX_ORDERS;
        if (q->orders[index].tableNum == tableNum) {
            if (q->orders[index].timestamp < minTimestamp) {
                minTimestamp = q->orders[index].timestamp;
                minIndex = index;
            }
        }
    }

    // 가장 오래된 주문 제거
    if (minIndex != -1) {
        for (int i = minIndex; i != q->rear; i = (i + 1) % MAX_ORDERS) {
            q->orders[i] = q->orders[(i + 1) % MAX_ORDERS];
        }
        q->rear = (q->rear - 1 + MAX_ORDERS) % MAX_ORDERS;
    }
}



void addOrder() {
    int tableNum, menuNum, quantity;
    printf("주문을 추가할 테이블 번호를 입력하세요: ");
    scanf("%d", &tableNum);
    if (tableNum <= 0 || tableNum > tableCount || tables[tableNum - 1].guestCount == 0) {
        printf("손님이 없는 테이블입니다.\n");
        Sleep(1000);
        return;
    }

    printf("===== 메뉴 목록 =====\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - %d원\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("====================\n");

    while (1) {
        printf("주문할 메뉴 번호와 수량을 입력하세요 (0 입력 시 종료): ");
        scanf("%d", &menuNum);
        if (menuNum == 0) break;
        if (menuNum < 1 || menuNum > menuCount) {
            printf("잘못된 메뉴 번호입니다.\n");
            Sleep(1000);
            continue;
        }
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("수량은 1개 이상이어야 합니다.\n");
            Sleep(1000);
            continue;
        }
        tables[tableNum - 1].orderedMenu[menuNum - 1] += quantity;
        tables[tableNum - 1].totalCost += menu[menuNum - 1].price * quantity;
        tables[tableNum - 1].hasOrdered = 1;
        enqueueOrder(tableNum - 1, menuNum - 1, quantity);
        printf("%s %d개 주문이 추가되었습니다.\n", menu[menuNum - 1].name, quantity);
        Sleep(1000);
        bufClear();
    }
}
