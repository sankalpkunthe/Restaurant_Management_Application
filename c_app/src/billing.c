#include <stdio.h>
#include <string.h>
#include "../models/order_model.h"
#include "../include/billing.h"
#include "../include/customer.h"

#define ORDER_FILE "data/orders.dat"

float calculateGST(float amount) {
    return amount * 0.05f;
}

float calculateBill(float amount) {
    return amount + calculateGST(amount);
}

void generateBill() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Orders Found!\n");
        return;
    }

    printf("\nAvailable Customers:\n");
    viewCustomers();

    int customerId;

    printf("\nEnter Customer ID: ");
    scanf("%d", &customerId);

    Order order;
    float subtotal = 0;
    int found = 0;

    char customerName[50] = "";

    printf("\n============================================================\n");
    printf("                        INVOICE\n");
    printf("============================================================\n");

    printf("%-10s %-20s %-8s %-10s\n", "ORDER ID", "ITEM", "QTY", "AMOUNT");

    printf("------------------------------------------------------------\n");

    while(fread(&order, sizeof(Order), 1, fp)) {
        if(order.customerId == customerId) {
            found = 1;
            strcpy(customerName, order.customerName);
            subtotal += order.totalAmount;

            printf("%-10d %-20s %-8d %-10.2f\n", order.orderId, order.foodName, order.quantity, order.totalAmount);
        }
    }

    fclose(fp);

    if(!found) {
        printf("\nNo Orders Found For Customer!\n");
        return;
    }

    float gst = calculateGST(subtotal);
    float finalBill = calculateBill(subtotal);
        
    printf("------------------------------------------------------------\n");
    printf("\nCustomer ID : %d\n", customerId);
    printf("Customer    : %s\n", customerName);
    printf("\nSubtotal    : %.2f\n", subtotal);
    printf("GST (5%%)    : %.2f\n", gst);
    printf("Final Total : %.2f\n", finalBill);
    printf("============================================================\n");
}