#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <Windows.h>
//
#include "Data.h"
extern void setupRestaurant();
extern void displayBase();
extern void addOrder();
extern void completeServing();
extern void assignGuest();
extern void checkout();
extern void displayInfo();
extern void generateReceipt();
int main() {
    setupRestaurant();
    while (1) {
        displayBase();
        int choice;
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            assignGuest();
            break;
        case 2:
            addOrder();
            break;
        case 3:
            completeServing();
            break;
        case 4:
            checkout();
            break;
        case 5:
            displayInfo();
            break;
        case 0:
            printf("프로그램을 종료합니다.\n");
            return 0;
        default:
            printf("잘못된 선택입니다.\n");
            Sleep(1000);
        }
    }
}
