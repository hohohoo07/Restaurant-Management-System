#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Data.h"

void saveReceiptToFile(const char* receiptContent) {
    char fileName[256];
    sprintf(fileName, "receipt_주문번호_%d.txt", receiptNum + 1);
    FILE* file = fopen(fileName, "wt");
    if (file != NULL) {
        fputs(receiptContent, file);
        receiptNum++;
        fclose(file);
    }
    else {
        perror("파일을 저장하는데 실패했습니다");
    }
}

// 영수증 생성 함수
void generateReceipt(int tableNum) {
    char receiptContent[1024] = { 0 };
    char buffer[256];

    strcat(receiptContent, "\n===== 영수증 내역 =====\n");
    if (tables[tableNum].guestCount > 0) {
        sprintf(buffer, "\n%d번테이블:\n", tableNum + 1);
        strcat(receiptContent, buffer);
        sprintf(buffer, "  인원 수: %d명\n", tables[tableNum].guestCount);
        strcat(receiptContent, buffer);
        strcat(receiptContent, "  주문 내역:\n");
        for (int j = 0; j < menuCount; j++) {
            if (tables[tableNum].orderedMenu[j] > 0) {
                sprintf(buffer, "    - %s: %d개 (총 %d원)\n",
                    menu[j].name,
                    tables[tableNum].orderedMenu[j],
                    menu[j].price * tables[tableNum].orderedMenu[j]);
                strcat(receiptContent, buffer);
            }
        }
        sprintf(buffer, "  총 금액: %d원\n", tables[tableNum].totalCost);
        strcat(receiptContent, buffer);
    }

    printf("%s", receiptContent);
    saveReceiptToFile(receiptContent);
}