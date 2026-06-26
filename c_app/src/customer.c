#include <stdio.h>
#include <string.h>

#include "../include/customer.h"
#include "../models/customer_model.h"

#include <stddef.h>
#include "../include/utils.h"

#define CUSTOMER_FILE "data/customers.dat"

void addCustomer() {
    FILE *fp = fopen(CUSTOMER_FILE, "ab");

    if(fp == NULL) {
        printf("\nUnable to open file.\n");
        return;
    }

    Customer customer;

    customer.customerId = getNextId(CUSTOMER_FILE, sizeof(Customer), offsetof(Customer, customerId), 1000);

printf("Generated Customer ID: %d\n", customer.customerId);

    getchar();
    printf("Customer Name: ");
    fgets(customer.name, sizeof(customer.name), stdin);
    customer.name[strcspn(customer.name, "\n")] = '\0';

    printf("Phone Number: ");
    fgets(customer.phone, sizeof(customer.phone), stdin);
    customer.phone[strcspn(customer.phone, "\n")] = '\0';

    fwrite(&customer, sizeof(Customer), 1, fp);
    fclose(fp);

    printf("\nCustomer Added Successfully!\n");
}

void viewCustomers() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Customer Records Found.\n");
        return;
    }

    Customer customer;
    printf("\n----------------------------------------------------\n");
    printf("%-10s %-25s %-15s\n", "ID", "NAME", "PHONE");
    printf("----------------------------------------------------\n");

    while(fread(&customer, sizeof(Customer), 1, fp)) {
        printf("%-10d %-25s %-15s\n", customer.customerId, customer.name, customer.phone);
    }

    fclose(fp);
}

void searchCustomer() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo Customer Records Found.\n");
        return;
    }

    int customerId;
    int found = 0;
    Customer customer;

    printf("\nEnter Customer ID: ");
    scanf("%d", &customerId);

    while(fread(&customer, sizeof(Customer), 1, fp)) {
        if(customer.customerId == customerId) {
            found = 1;
            printf("\nCustomer Found:\n\n");
            printf("ID    : %d\n", customer.customerId);
            printf("Name  : %s\n", customer.name);
            printf("Phone : %s\n", customer.phone);
            break;
        }
    }

    if(!found) {
        printf("\nCustomer Not Found.\n");
    }

    fclose(fp);
}


void deleteCustomer() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");

    if(fp == NULL) {
        printf("\nNo Customer Records Found.\n");
        return;
    }

    FILE *temp = fopen("data/temp.dat", "wb");

    int customerId;
    int found = 0;
    Customer customer;

    printf("\nEnter Customer ID: ");
    scanf("%d", &customerId);

    while(fread(&customer, sizeof(Customer), 1, fp)) {
        if(customer.customerId == customerId) {
            found = 1;
            continue;
        }
        fwrite(&customer, sizeof(Customer), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(CUSTOMER_FILE);

    rename("data/temp.dat", CUSTOMER_FILE);

    if(found)
        printf("\nCustomer Deleted Successfully\n");
    else
        printf("\nCustomer Not Found.\n");
}


void customerManagement() {
    int choice;
    do {
        printf("\n----------------------------------\n");
        printf("      CUSTOMER MANAGEMENT\n");
        printf("---------------------------------\n");
        printf("1. Add Customer\n");
        printf("2. View Customers\n");
        printf("3. Search Customer\n");
        printf("4. Delete Customer\n");
        printf("0. Back\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addCustomer();
                break;

            case 2:
                viewCustomers();
                break;

            case 3:
                searchCustomer();
                break;

            case 4:
                deleteCustomer();
                break;

            case 0:
                break;

            default:
                printf("\nInvalid Choice\n");
        }
    } while(choice != 0);
}

Customer* getCustomerById(int customerId) {
    static Customer customer;

    FILE *fp = fopen(CUSTOMER_FILE, "rb");

    if(fp == NULL)
        return NULL;

    while(fread(&customer, sizeof(Customer), 1, fp)) {
        if(customer.customerId == customerId) {
            fclose(fp);
            return &customer;
        }
    }

    fclose(fp);
    return NULL;
}