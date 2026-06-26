#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H
#include <stdio.h>

FILE* openFile(const char* filename, const char* mode);
void closeFile(FILE* fp);

#endif