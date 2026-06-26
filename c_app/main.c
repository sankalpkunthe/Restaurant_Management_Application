#include <stdio.h>
#include "include/menu.h"
#include "include/order.h"
#include "include/billing.h"
#include "include/reservation.h"
#include "include/report.h"
#include "include/customer.h"
#include "include/auth.h"
#include "include/export.h"

int main() {
  initializeAdmin();
  if(!login()) {
        return 0;
    }

    int choice;
    do {
        printf("\n------------------------------------\n");
        printf(" RESTAURANT MANAGEMENT SYSTEM\n");
        printf("------------------------------------\n");

        printf("1. Menu Management\n");
        printf("2. Order Management\n");
        printf("3. Billing\n");
        printf("4. Reservation Management\n");
        printf("5. Reports\n");
        printf("6. Customer Management\n");
        printf("7. User Management\n");
        printf("8. Export Data For Website\n");
        printf("0. Exit\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                menuManagement();
                break;

            case 2:
                orderManagement();
                break;
            
            case 3:
                generateBill();
                break;

            case 4:
                reservationManagement();
                break;

            case 5:
                reportManagement();
                break;
            
            case 6:
                customerManagement();
                break;

            case 7:
                authManagement();
                break;
            
            case 8:
                exportAllData();
                break;

            case 0:
                printf("\nThank You\n");
                break;

            default:
                printf("\nInvalid Choice\n");
        }
    } while(choice != 0);
    return 0;
}