#include <stdio.h>

#include "../include/report.h"

#include "../models/order_model.h"
#include "../models/reservation_model.h"
#include "../models/food_item.h"

#define ORDER_FILE "data/orders.dat"
#define RESERVATION_FILE "data/reservations.dat"
#define MENU_FILE "data/menu.dat"

void totalRevenueReport() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Orders Found.\n");
        return;
    }

    Order order;
    float revenue = 0;

    while(fread(&order, sizeof(Order), 1, fp)) {
        revenue += order.totalAmount;
    }

    fclose(fp);

    printf("\n--------------------\n");
    printf("TOTAL REVENUE\n");
    printf("--------------------\n");
    printf("Revenue : %.2f\n", revenue);
}

void totalOrdersReport() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Orders Found.\n");
        return;
    }

    int count = 0;
    Order order;

    while(fread(&order, sizeof(Order), 1, fp)) {
        count++;
    }

    fclose(fp);
    printf("\nTotal Orders : %d\n", count);
}

void totalReservationsReport() {
    FILE *fp = fopen(RESERVATION_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Reservations Found.\n");
        return;
    }

    Reservation reservation;
    int count = 0;

    while(fread(&reservation, sizeof(Reservation), 1, fp)) {
        count++;
    }

    fclose(fp);
    printf("\nTotal Reservations : %d\n", count);
}

void inventoryReport() {
    FILE *fp = fopen(MENU_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Inventory Data.\n");
        return;
    }

    FoodItem item;
    printf("\n-----------------------------------------------\n");
    printf("%-5s %-20s %-10s\n", "ID", "ITEM", "STOCK");
    printf("-----------------------------------------------\n");

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        printf("%-5d %-20s %-10d\n", item.id, item.name, item.quantity);
    }

    fclose(fp);
}

void reportManagement() {
    int choice;
    do {
        printf("\n-----------------------------\n");
        printf("        REPORTS\n");
        printf("-----------------------------\n");
        printf("1. Total Revenue\n");
        printf("2. Total Orders\n");
        printf("3. Total Reservations\n");
        printf("4. Inventory Report\n");
        printf("5. Hello\n");
        printf("0. Back\n");
        printf("\nEnter Choice: ");

        scanf("%d", &choice);

        switch(choice) {
            case 1:
                totalRevenueReport();
                break;

            case 2:
                totalOrdersReport();
                break;

            case 3:
                totalReservationsReport();
                break;

            case 4:
                inventoryReport();
                break;
        }
    } while(choice != 0);
}