#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "../models/customer_model.h"

void customerManagement();
void addCustomer();
void viewCustomers();
void searchCustomer();
void deleteCustomer();
Customer* getCustomerById(int customerId);

#endif