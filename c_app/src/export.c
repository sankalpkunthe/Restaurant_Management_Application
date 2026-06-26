#include <stdio.h>

#include "../include/export.h"

#include "../models/food_item.h"
#include "../models/order_model.h"
#include "../models/reservation_model.h"

#define MENU_FILE "data/menu.dat"
#define ORDER_FILE "data/orders.dat"
#define RESERVATION_FILE "data/reservations.dat"

void exportMenuJSON()
{
    FILE *in = fopen(MENU_FILE, "rb");

    if(in == NULL) {
        printf("\nMenu file not found.\n");
        return;
    }

    FILE *out = fopen("../website/data/menu.json", "w");
    FoodItem item;
    fprintf(out, "[\n");

    int first = 1;
    while(fread(&item, sizeof(FoodItem), 1, in)) {
        if(!first) fprintf(out, ",\n");

        fprintf(out, "  {\"id\":%d," "\"name\":\"%s\"," "\"category\":\"%s\"," "\"price\":%.2f," "\"quantity\":%d}", 
            item.id, item.name, item.category, item.price, item.quantity);

        first = 0;
    }

    fprintf(out, "\n]");
    fclose(in);
    fclose(out);

    printf("\nMenu exported.\n");
}

void exportOrdersJSON() {
    printf("Entered exportOrdersJSON()\n");
    FILE *in = fopen(ORDER_FILE, "rb");

    if(in == NULL) {
        printf("Orders file not found.\n");
        return;
    }
    printf("orders.dat opened successfully\n");

    FILE *out = fopen("../website/data/orders.json", "w");

    if(out == NULL) {
        printf("Failed to create orders.json\n");
        fclose(in);
        return;
    }

    printf("orders.json opened successfully\n");
    Order order;
    int count = 0;
    fprintf(out, "[\n");

    int first = 1;
    while(fread(&order, sizeof(Order), 1, in)) {
        count++;
        printf("Reading order id = %d\n", order.orderId);
        if(!first) fprintf(out, ",\n");

        fprintf(out, "  {\"orderId\":%d," "\"customer\":\"%s\"," "\"food\":\"%s\"," "\"quantity\":%d," "\"total\":%.2f}",
                order.orderId, order.customerName, order.foodName, order.quantity, order.totalAmount);

        first = 0;
    }

    printf("Total orders exported = %d\n", count);
    fprintf(out, "\n]");
    fclose(in);
    fclose(out);

    printf("Orders exported successfully\n");
}

void exportReservationsJSON() {
    FILE *in = fopen(RESERVATION_FILE, "rb");

    if(in == NULL) {
        printf("\nReservation file not found.\n");
        return;
    }

    FILE *out = fopen("../website/data/reservations.json", "w");
    Reservation reservation;
    fprintf(out, "[\n");
    int first = 1;

    while(fread(&reservation, sizeof(Reservation), 1, in)) {
        if(!first) fprintf(out, ",\n");

        fprintf(out, "  {\"id\":%d," "\"name\":\"%s\"," "\"phone\":\"%s\"," "\"table\":%d," "\"date\":\"%s\"," "\"time\":\"%s\"}",
                reservation.reservationId, reservation.customerName, reservation.phone, reservation.tableNumber, reservation.date, reservation.time);

        first = 0;
    }

    fprintf(out, "\n]");
    fclose(in);
    fclose(out);

    printf("\nReservations exported.\n");
}

void exportReportJSON() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    float revenue = 0;
    int orders = 0;

    Order order;

    if(fp != NULL) {
        while(fread(&order, sizeof(Order), 1, fp)) {
            revenue += order.totalAmount;
            orders++;
        }
        fclose(fp);
    }

    fp = fopen(RESERVATION_FILE, "rb");
    int reservations = 0;
    Reservation reservation;

    if(fp != NULL) {
        while(fread(&reservation, sizeof(Reservation), 1, fp)) {
            reservations++;
        }
        fclose(fp);
    }

    FILE *out = fopen("../website/data/report.json", "w");

    fprintf(out, "{\n" "\"totalRevenue\": %.2f,\n" "\"totalOrders\": %d,\n" "\"totalReservations\": %d\n" "}",
            revenue, orders, reservations);
    fclose(out);

    printf("\nReport exported.\n");
}

void exportAllData() {
    exportMenuJSON();
    exportOrdersJSON();
    exportReservationsJSON();
    exportReportJSON();
    printf("\nAll data exported successfully.\n");
}