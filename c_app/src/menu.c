#include <stdio.h>
#include <string.h>

#include "../include/menu.h"
#include "../models/food_item.h"
#include "../include/export.h"

#include <stddef.h>
#include "../include/utils.h"

#define MENU_FILE "data/menu.dat"

void addFoodItem() {
    FILE *fp = fopen(MENU_FILE, "ab");
    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    FoodItem item;
    item.id = getNextId( MENU_FILE, sizeof(FoodItem), offsetof(FoodItem, id), 1);

printf("Generated Food ID: %d\n", item.id);

    getchar();
    printf("Enter Food Name: ");
    fgets(item.name, sizeof(item.name), stdin);
    item.name[strcspn(item.name, "\n")] = '\0';

    printf("Enter Category: ");
    fgets(item.category, sizeof(item.category), stdin);
    item.category[strcspn(item.category, "\n")] = '\0';

    printf("Enter Price: ");
    scanf("%f", &item.price);

    printf("Enter Quantity: ");
    scanf("%d", &item.quantity);

    fwrite(&item, sizeof(FoodItem), 1, fp);
    fclose(fp);

    exportMenuJSON();

    printf("\nFood Item Added Successfully\n");
}

void displayMenu() {
    FILE *fp = fopen(MENU_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo menu items available.\n");
        return;
    }

    FoodItem item;

    printf("\n-----------------------------------------------------------\n");
    printf("%-5s %-20s %-15s %-10s %-10s\n", "ID", "NAME", "CATEGORY", "PRICE", "QTY");
    printf("-----------------------------------------------------------\n");

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        printf("%-5d %-20s %-15s %-10.2f %-10d\n", item.id, item.name, item.category, item.price, item.quantity);
    }

    fclose(fp);
}

void updateFoodItem() {
    FILE *fp = fopen(MENU_FILE, "rb+");
    if(fp == NULL) {
        printf("\nNo menu items available.\n");
        return;
    }

    int id;
    int found = 0;
    FoodItem item;
    displayMenu();

    printf("\nEnter Food ID to Update: ");
    scanf("%d", &id);

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        if(item.id == id) {
            found = 1;

            getchar();
            printf("Enter New Name: ");
            fgets(item.name, sizeof(item.name), stdin);
            item.name[strcspn(item.name, "\n")] = '\0';

            printf("Enter New Category: ");
            fgets(item.category, sizeof(item.category), stdin);
            item.category[strcspn(item.category, "\n")] = '\0';

            printf("Enter New Price: ");
            scanf("%f", &item.price);

            printf("Enter New Quantity: ");
            scanf("%d", &item.quantity);

            fseek(fp, -(long)sizeof(FoodItem), SEEK_CUR); //move one step back
            fwrite(&item, sizeof(FoodItem), 1, fp);

            exportMenuJSON();
            printf("\nFood Item Updated Successfully\n");
            break;
        }
    }

    if(!found) {
        printf("\nFood Item Not Found\n");
    }

    fclose(fp);
}

void deleteFoodItem() {
    FILE *fp = fopen(MENU_FILE, "rb");
    if(fp == NULL) {
        printf("\nNo menu items available.\n");
        return;
    }

    FILE *temp = fopen("data/temp.dat", "wb");
    int id;
    int found = 0;
    FoodItem item;
    displayMenu();

    printf("\nEnter Food ID to Delete: ");
    scanf("%d", &id);

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        if(item.id == id) {
            found = 1;
            continue;
        }
        fwrite(&item, sizeof(FoodItem), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(MENU_FILE);
    rename("data/temp.dat", MENU_FILE);
    
    exportMenuJSON();

    if(found)
        printf("\nFood Item Deleted Successfully\n");
    else
        printf("\nFood Item Not Found\n");
}

void menuManagement() {
    int choice;
    do {
        printf("\n--------------------------------\n");
        printf("      MENU MANAGEMENT\n");
        printf("--------------------------------\n");

        printf("1. Add Food Item\n");
        printf("2. Display Menu\n");
        printf("3. Update Food Item\n");
        printf("4. Delete Food Item\n");
        printf("0. Back\n");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addFoodItem();
                break;

            case 2:
                displayMenu();
                break;

            case 3:
                updateFoodItem();
                break;

            case 4:
                deleteFoodItem();
                break;

            case 0:
                break;

            default:
                printf("\nInvalid Choice!\n");
        }
    } while(choice != 0);
}

FoodItem* getFoodById(int id) {
    static FoodItem item;
    FILE *fp = fopen(MENU_FILE, "rb");

    if(fp == NULL)
        return NULL;

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        if(item.id == id) {
            fclose(fp);
            return &item;
        }
    }

    fclose(fp);
    return NULL;
}

int updateFoodQuantity(int foodId, int quantityOrdered) {
    FILE *fp = fopen(MENU_FILE, "rb+");
    if(fp == NULL)
        return 0;

    FoodItem item;

    while(fread(&item, sizeof(FoodItem), 1, fp)) {
        if(item.id == foodId) {
            if(item.quantity < quantityOrdered) {
                fclose(fp);
                return 0;
            }

            item.quantity -= quantityOrdered;

            fseek(fp, -(long)sizeof(FoodItem), SEEK_CUR);
            fwrite(&item, sizeof(FoodItem), 1, fp);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}