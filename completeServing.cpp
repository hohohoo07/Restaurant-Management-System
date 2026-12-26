#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#include <stdio.h>
#include <Windows.h>
#include "Data.h"

void completeServing() {
    int tableNum;
    printf("서빙 완료할 테이블 번호를 입력하세요: ");
    scanf("%d", &tableNum);

    // 입력된 테이블 번호 검증
    if (tableNum <= 0 || tableNum > tableCount || tables[tableNum - 1].guestCount == 0) {
        printf("손님이 없는 테이블입니다.\n");
        Sleep(1000);
        return;
    }

    // 큐에서 해당 테이블의 가장 오래된 주문 제거
    dequeueOrder(tableNum - 1);

    // 테이블 서빙 완료 처리
    tables[tableNum - 1].hasOrdered = 0;
    printf("%d번 테이블의 서빙이 완료되었습니다.\n", tableNum);
    Sleep(1000);
}
