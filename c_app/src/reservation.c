#include <stdio.h>
#include <string.h>

#include "../include/reservation.h"
#include "../models/reservation_model.h"
#include "../include/export.h"

#include <stddef.h>
#include "../include/utils.h"

#define RESERVATION_FILE "data/reservations.dat"
#define TOTAL_TABLES 20

int isTableBooked(int tableNumber, const char *date, const char *time) {
    FILE *fp = fopen(RESERVATION_FILE, "rb");
    if(fp == NULL) return 0;

    Reservation reservation;
    while(fread(&reservation, sizeof(Reservation), 1, fp)) {
        if(reservation.tableNumber == tableNumber && strcmp(reservation.date, date) == 0 && strcmp(reservation.time, time) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void reserveTable() {
    FILE *fp = fopen(RESERVATION_FILE, "ab");
    if(fp == NULL) {
        printf("\nUnable to open file.\n");
        return;
    }

    Reservation reservation;
    reservation.reservationId = getNextId(RESERVATION_FILE, sizeof(Reservation), offsetof(Reservation, reservationId), 8000);

    printf("Generated Reservation ID: %d\n", reservation.reservationId);

    getchar();
    printf("Customer Name: ");
    fgets(reservation.customerName, sizeof(reservation.customerName), stdin);
    reservation.customerName[strcspn(reservation.customerName, "\n")] = '\0';

    printf("Phone Number: ");
    fgets(reservation.phone, sizeof(reservation.phone), stdin);
    reservation.phone[strcspn(reservation.phone, "\n")] = '\0';

    printf("Date (DD/MM/YYYY): ");
    scanf("%s", reservation.date);
    printf("Time (HH:MM): ");
    scanf("%s", reservation.time);
    printf("Table Number (1-%d): ", TOTAL_TABLES);
    scanf("%d", &reservation.tableNumber);

    if(isTableBooked(reservation.tableNumber, reservation.date, reservation.time)) {
        printf("\nTable Already Reserved!\n");
        fclose(fp);
        return;
    }

    fwrite(&reservation, sizeof(Reservation), 1, fp);
    fclose(fp);

    exportReservationsJSON();
    exportReportJSON();
    printf("\nReservation Successful!\n");
}

void displayReservations() {
    FILE *fp = fopen(RESERVATION_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Reservations Found.\n");
        return;
    }

    Reservation reservation;
    printf("\n------------------------------------------------------------------------------\n");
    printf("%-8s %-20s %-15s %-8s %-12s %-8s\n", "ID", "NAME", "PHONE", "TABLE", "DATE", "TIME");
    printf("------------------------------------------------------------------------------\n");

    while(fread(&reservation, sizeof(Reservation), 1, fp)) {
        printf("%-8d %-20s %-15s %-8d %-12s %-8s\n", reservation.reservationId, reservation.customerName, reservation.phone, reservation.tableNumber, reservation.date, reservation.time);
    }

    fclose(fp);
}

void cancelReservation() {
    FILE *fp = fopen(RESERVATION_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Reservations Found.\n");
        return;
    }

    FILE *temp = fopen("data/temp.dat", "wb");
    int reservationId;
    int found = 0;

    Reservation reservation;
    printf("\nEnter Reservation ID: ");
    scanf("%d", &reservationId);

    while(fread(&reservation, sizeof(Reservation), 1, fp)) {
        if(reservation.reservationId == reservationId) {
            found = 1;
            continue;
        }

        fwrite(&reservation, sizeof(Reservation), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(RESERVATION_FILE);
    rename("data/temp.dat", RESERVATION_FILE);

    exportReservationsJSON();
    exportReportJSON();

    if(found)
        printf("\nReservation Cancelled.\n");
    else
        printf("\nReservation Not Found.\n");
}

void reservationManagement() {
    int choice;
    do {
        printf("\n---------------------------------\n");
        printf("     RESERVATION MANAGEMENT\n");
        printf("---------------------------------\n");

        printf("1. Reserve Table\n");
        printf("2. View Reservations\n");
        printf("3. Cancel/Remove Reservation\n");
        printf("0. Back\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                reserveTable();
                break;

            case 2:
                displayReservations();
                break;

            case 3:
                cancelReservation();
                break;
        }
    } while(choice != 0);
}