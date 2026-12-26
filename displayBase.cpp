#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Data.h"
#include "struct.h"

void displayBase() {
    system("cls");
    printf("===== %s =====\n\n\n\n", restaurantName);

    printf("현재 조리 중인 메뉴 (주문 순서대로):\n");
    if (isQueueEmpty()) {
        printf("조리 중인 메뉴가 없습니다.\n");
    }
    else {
        OrderQueue* q = &orderQueue;
        int i = q->front;
        while (i != q->rear) {
            Order* order = &q->orders[i];
            printf("[테이블 %d - %s %d개] -> ", order->tableNum + 1, menu[order->menuIndex].name, order->quantity);
            i = (i + 1) % MAX_ORDERS;
        }
    }

    printf("\n\n테이블 상태:\n");
    // 기존 테이블 상태 출력 코드 유지
    const int boxWidth = 18;  // 박스의 고정 너비
    const int boxHeight = 3; // 박스 내부 텍스트 줄 수

    for (int i = 0; i < tableCount; i += 4) {
        for (int j = 0; j < 4 && (i + j) < tableCount; j++) {
            printf("┌");
            for (int k = 0; k < boxWidth; k++) {
                printf("─");
            }
            printf("┐  ");
        }
        printf("\n");

        // 테이블 번호 출력
        for (int j = 0; j < 4 && (i + j) < tableCount; j++) {
            char tableInfo[boxWidth + 1];
            snprintf(tableInfo, sizeof(tableInfo), "테이블 %d", i + j + 1);
            int padding = (boxWidth - strlen(tableInfo)) / 2; // 중앙 정렬 패딩 계산
            printf("│");
            for (int p = 0; p < padding; p++) printf(" ");
            printf("%s", tableInfo);
            for (int p = 0; p < boxWidth - strlen(tableInfo) - padding; p++) printf(" ");
            printf("│  ");
        }
        printf("\n");

        for (int j = 0; j < 4 && (i + j) < tableCount; j++) {
            char tableStatus[boxWidth + 1];
            if (tables[i + j].guestCount > 0) {
                snprintf(tableStatus, sizeof(tableStatus), "손님(%d명)", tables[i + j].guestCount);
            }
            else {
                snprintf(tableStatus, sizeof(tableStatus), "빈 테이블");
            }
            int padding = (boxWidth - strlen(tableStatus)) / 2; // 중앙 정렬 패딩 계산
            printf("│");
            for (int p = 0; p < padding; p++) printf(" ");
            printf("%s", tableStatus);
            for (int p = 0; p < boxWidth - strlen(tableStatus) - padding; p++) printf(" ");
            printf("│  ");
        }
        printf("\n");

        for (int j = 0; j < 4 && (i + j) < tableCount; j++) {
            char orderInfo[boxWidth + 1];
            if (tables[i + j].guestCount > 0) {
                snprintf(orderInfo, sizeof(orderInfo), "총 주문: %d원", tables[i + j].totalCost);
            }
            else {
                snprintf(orderInfo, sizeof(orderInfo), " ");
            }
            int padding = (boxWidth - strlen(orderInfo)) / 2; // 중앙 정렬 패딩 계산
            printf("│");
            for (int p = 0; p < padding; p++) printf(" ");
            printf("%s", orderInfo);
            for (int p = 0; p < boxWidth - strlen(orderInfo) - padding; p++) printf(" ");
            printf("│  ");
        }
        printf("\n");

        for (int j = 0; j < 4 && (i + j) < tableCount; j++) {
            printf("└");
            for (int k = 0; k < boxWidth; k++) {
                printf("─");
            }
            printf("┘  ");
        }
        printf("\n\n");
    }

    printf("\n1. 손님 입장 | 2. 주문 추가 | 3. 서빙 완료 | 4. 손님 퇴장 | 5. 정보 확인 | 0. 종료\n");
}
