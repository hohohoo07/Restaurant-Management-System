#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <Windows.h>
#include "Data.h"

extern void bufClear();

void assignGuest() {
    int tableNum, guestCount;
    printf("손님을 배치할 테이블 번호를 입력하세요: ");
    if (scanf("%d", &tableNum) != 1) { // 숫자가 아닌 입력일 경우
        printf("잘못된 입력입니다. 숫자를 입력해주세요.\n");
        bufClear();
        Sleep(1000); // 1초 대기
        return;
    }
    if (tableNum <= 0 || tableNum > tableCount) {
        printf("잘못된 테이블 번호입니다.\n");
        bufClear();
        Sleep(1000);
        return;
    }
    if (tables[tableNum - 1].guestCount > 0) {
        printf("이미 손님이 배치된 테이블입니다.\n");
        Sleep(1000);
        return;
    }
    printf("손님 수를 입력하세요: ");
    scanf("%d", &guestCount);

    tables[tableNum - 1].guestCount = guestCount;
    printf("손님이 %d번 테이블에 배치되었습니다.\n", tableNum);
    Sleep(1000);
}
