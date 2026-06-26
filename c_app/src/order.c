#include <stdio.h>
#include <string.h>

#include "../include/order.h"
#include "../include/menu.h"

#include "../models/order_model.h"
#include "../models/food_item.h"

#include "../include/customer.h"
#include "../models/customer_model.h"
#include "../include/export.h"

#include <stddef.h>
#include "../include/utils.h"

#define ORDER_FILE "data/orders.dat"

void placeOrder() {
    FILE *fp = fopen(ORDER_FILE, "ab");
    if(fp == NULL) {
        printf("Unable to open orders file.\n");
        return;
    }

    Order order;

    order.orderId = getNextId(ORDER_FILE, sizeof(Order), offsetof(Order, orderId), 5000);
    printf("Generated Order ID: %d\n", order.orderId);

    viewCustomers();

    printf("Enter Customer ID: ");
    scanf("%d", &order.customerId);

    Customer *customer = getCustomerById(order.customerId);
    if(customer == NULL) {
        printf("\nCustomer Not Found!\n");
        fclose(fp);
        return;
    }

    strcpy(order.customerName, customer->name);

    displayMenu();

    printf("\nEnter Food ID: ");
    scanf("%d", &order.foodId);

    FoodItem *food = getFoodById(order.foodId);

    if(food == NULL) {
        printf("\nFood Item Not Found!\n");
        fclose(fp);
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &order.quantity);

    if(!updateFoodQuantity(order.foodId, order.quantity)) {
        printf("\nInsufficient Stock!\n");
        fclose(fp);
        return;
    }

    strcpy(order.foodName, food->name);
    order.unitPrice = food->price;
    order.totalAmount = order.quantity * food->price;

    fwrite(&order, sizeof(Order), 1, fp);
    fclose(fp);

    exportOrdersJSON();
    exportReportJSON();

    printf("\nOrder Placed Successfully!\n");
    printf("Total Amount: %.2f\n", order.totalAmount);
}

void displayOrders() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Orders Found!\n");
        return;
    }

    Order order;
    printf("\n---------------------------------------------------------------\n");
    printf("%-8d %-15s %-20s %-8d %-10.2f\n", order.orderId, order.customerName, order.foodName, order.quantity, order.totalAmount);
    printf("---------------------------------------------------------------\n");

    while(fread(&order, sizeof(Order), 1, fp)) {
        printf("%-8d %-20s %-10d %-10.2f %-10.2f\n", order.orderId, order.foodName, order.quantity, order.unitPrice, order.totalAmount);
    }

    fclose(fp);
}

void cancelOrder() {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Orders Found!\n");
        return;
    }

    FILE *temp = fopen("data/temp.dat", "wb");

    int id;
    int found = 0;
    Order order;

    printf("\nEnter Order ID: ");
    scanf("%d", &id);

    while(fread(&order, sizeof(Order), 1, fp)) {
        if(order.orderId == id) {
            found = 1;
            continue;
        }

        fwrite(&order, sizeof(Order), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(ORDER_FILE);
    rename("data/temp.dat", ORDER_FILE);

    if(found)
        printf("\nOrder Cancelled Successfully!\n");
    else
        printf("\nOrder Not Found!\n");
}

void orderManagement() {
    int choice;
    do {
        printf("\n--------------------------------\n");
        printf("      ORDER MANAGEMENT\n");
        printf("--------------------------------\n");

        printf("1. Place Order\n");
        printf("2. View Orders\n");
        printf("3. Cancel Order\n");
        printf("0. Back\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                placeOrder();
                break;

            case 2:
                displayOrders();
                break;

            case 3:
                cancelOrder();
                break;
        }
    } while(choice != 0);
}