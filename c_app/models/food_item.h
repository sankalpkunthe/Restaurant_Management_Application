#ifndef FOOD_ITEM_H
#define FOOD_ITEM_H

typedef struct {
  int id;
  char name[50];
  char category[50];
  float price;
  int quantity;
} FoodItem;

#endif