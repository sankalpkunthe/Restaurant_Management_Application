#include <stdio.h>
#include <string.h>

#include "../include/auth.h"
#include "../models/user_model.h"

#define USER_FILE "data/users.dat"

void initializeAdmin() {
    FILE *fp = fopen(USER_FILE, "rb");

    if(fp != NULL) {
        fclose(fp);
        return;
    }

    fp = fopen(USER_FILE, "wb");

    User admin = {
        1,
        "admin",
        "admin123",
        "ADMIN"
    };

    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login() {
    FILE *fp = fopen(USER_FILE, "rb");

    if(fp == NULL) {
        printf("Users file missing.\n");
        return 0;
    }

    char username[30];
    char password[30];

    User user;

    printf("\n---------- LOGIN ----------\n");

    printf("Username: ");
    scanf("%29s", username);

    printf("Password: ");
    scanf("%29s", password);

    while(fread(&user, sizeof(User), 1, fp)) {
        if(strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0) {
            fclose(fp);
            printf("\nLogin Successful\n");
            return 1;
        }
    }
    fclose(fp);

    printf("\nInvalid Credentials\n");
    return 0;
}


void authManagement()
{
    int choice;

    do
    {
        printf("\n=================================\n");
        printf("       USER MANAGEMENT\n");
        printf("=================================\n");

        printf("\nEnter Choice: ");

        scanf("%d", &choice);

    } while(choice != 0);
}