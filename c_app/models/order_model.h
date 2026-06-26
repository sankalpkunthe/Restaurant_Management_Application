#ifndef ORDER_MODEL_H
#define ORDER_MODEL_H

typedef struct{
    int orderId;
    int customerId;
    char customerName[50];
    int foodId;
    char foodName[50];
    int quantity;
    float unitPrice;
    float totalAmount;
} Order;

#endif