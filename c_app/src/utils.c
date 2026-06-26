#include <stdio.h>

#include "../include/utils.h"

int getNextId(const char *filename, size_t structSize, size_t idOffset, int startingId) {
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL) return startingId;

    int maxId = startingId - 1;
    char buffer[512];

    while(fread(buffer, structSize, 1, fp)) {
        int currentId = *(int *)(buffer + idOffset);
        if(currentId > maxId) maxId = currentId;
    }

    fclose(fp);
    return maxId + 1;
}