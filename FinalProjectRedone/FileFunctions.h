#ifndef __FILE_FUNCTIONS__
#define __FILE_FUNCTIONS__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Functions.h"
#include "Date.h"

#define FREE_PTR_CLOSE_THE_FILE_AND_RETURN_0(ptr,fp) {free(ptr),fclose(fp);return 0;}
#define CLOSE_THE_FILE_AND_RETURN_0(fp) {fclose(fp);return 0;}

int		writeStringToFile(const char* str, FILE* fp, const char* msg);
int		writeCharsToFile(const char* arr, int size, FILE* fp, const char* msg);
int		writeIntToFile(int val, FILE* fp, const char* msg);
int		writeDoubleToFile(double val, FILE* fp, const char* msg);

char*	readStringFromFile(FILE* fp, const char* msg);
char*	readDynStringFromTextFile(FILE* fp);
int		readFixSizeStrFromFile(char* arr, FILE* fp, const char* msg);
int		readCharsFromFile(char* arr, int size, FILE* fp, const char* msg);
int		readIntFromFile(int* val, FILE* fp, const char* msg);
double	readDoubleFromFile(double* val, FILE* fp, const char* msg);
#endif // !__FILE_FUNCTIONS__