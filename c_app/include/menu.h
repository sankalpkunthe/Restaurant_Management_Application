#ifndef MENU_H
#define MENU_H
#include "../models/food_item.h"

void menuManagement();

void addFoodItem();
void displayMenu();
void updateFoodItem();
void deleteFoodItem();
int updateFoodQuantity(int foodId, int quantityOrdered);
FoodItem* getFoodById(int foodId);

#endif