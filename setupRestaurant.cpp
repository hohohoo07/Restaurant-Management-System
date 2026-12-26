#define _CRT_SECURE_NO_WARNINGS

#include <Windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "Data.h"

void bufClear() {
    while(getchar() != '\n') {
        continue;
    }
}

// 쉼표 제거 함수
void removeCommas(char* str) {
    char* src = str;
    char* dest = str;

    while (*src) {
        if (*src != ',') {  // 쉼표가 아닌 경우 복사
            *dest++ = *src;
        }
        src++;
    }
    *dest = '\0';  // 문자열 끝
}

void setupRestaurant() {
    printf("가게 이름을 입력하세요: ");
    scanf(" %[^\n]", restaurantName);

    char tableCountInput[10];
    printf("테이블 수를 입력하세요 (최대 %d): ", MAX_TABLES);
    scanf("%s", tableCountInput);
    for (int i = 0; i < strlen(tableCountInput); i++) {
        if (!isdigit(tableCountInput[i])) {
            printf("잘못된 테이블 수입니다. 프로그램을 종료합니다.\n");
            Sleep(1000);
            exit(1);
        }
    }
    tableCount = atoi(tableCountInput);

    if (tableCount <= 0 || tableCount > MAX_TABLES) {
        printf("잘못된 테이블 수입니다. 프로그램을 종료합니다.\n");
        Sleep(1000);
        exit(1);
    }
    bufClear();

    char menuCountInput[10];
    printf("메뉴 개수를 입력하세요 (최대 %d): ", MAX_MENU);
    scanf("%s", menuCountInput);
    for (int i = 0; i < strlen(menuCountInput); i++) {
        if (!isdigit(menuCountInput[i])) {
            printf("잘못된 메뉴 수입니다. 프로그램을 종료합니다.\n");
            Sleep(1000);
            exit(1);
        }
    }
	menuCount = atoi(menuCountInput);
    if (menuCount <= 0 || menuCount > MAX_MENU) {
        printf("잘못된 메뉴 수입니다. 프로그램을 종료합니다.\n");
        Sleep(1000);
        exit(1);
    }
    bufClear();

    for (int i = 0; i < menuCount; i++) {
        char priceInput[20];  // 가격을 문자열로 임시 저장
        printf("메뉴 %d 이름과 가격을 입력하세요: ", i + 1);
        scanf("%s %s", menu[i].name, priceInput);  // 가격은 문자열로 입력
        removeCommas(priceInput);  // 쉼표 제거
        menu[i].price = atoi(priceInput);  // 문자열을 정수로 변환
        bufClear();
    }
    
    printf("가게 설정이 완료되었습니다!\n");
    Sleep(1000);
}