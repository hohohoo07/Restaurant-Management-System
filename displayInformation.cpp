#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "Data.h"
extern Menu menu[];

void displayInfo() {
    int choice;
    while (1) {
        system("cls");
        printf("===== 정보 확인 =====\n");
        printf("1. 메뉴 목록\n2. 총 매출액\n3. 판매된 메뉴 내역\n0. 메인 화면으로 돌아가기\n");
        printf("선택: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("\n===== 메뉴 목록 =====\n");
            for (int i = 0; i < menuCount; i++) {
                printf("%s - %d원\n", menu[i].name, menu[i].price);
            }
            break;
        case 2:
            printf("\n===== 총 매출액 =====\n");
            printf("총 매출액: %d원\n", totalRevenue);
            break;
        case 3:
            printf("\n===== 판매된 메뉴 내역 =====\n");
            for (int i = 0; i < menuCount; i++) {
                int soldcount = 0;
                for (int j = 0; j < tableCount; j++) {
                    soldcount += tables[j].orderedMenu[i];
                }
                printf("%s: %d개 판매\n", menu[i].name, menu[i].soldCount);
            }
            break;
        case 0:
            return; // 메인 화면으로 돌아가기
        default:
            printf("잘못된 선택입니다. 다시 입력해주세요.\n");
        }

        // 사용자 확인 후 돌아가기
        printf("\n엔터 키를 눌러 계속하세요...\n");
        getchar(); // 버퍼 비우기
        getchar(); // 사용자 입력 대기
    }
}