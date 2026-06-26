#ifndef USER_MODEL_H
#define USER_MODEL_H

typedef struct {
    int userId;
    char username[30];
    char password[30];
    char role[20];
} User;

#endif