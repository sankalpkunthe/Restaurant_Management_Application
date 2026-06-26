#ifndef RESERVATION_MODEL_H
#define RESERVATION_MODEL_H

typedef struct {
    int reservationId;
    char customerName[50];
    char phone[15];
    int tableNumber;
    char date[15];
    char time[10];
} Reservation;

#endif