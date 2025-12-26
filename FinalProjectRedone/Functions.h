#ifndef __FUNCTIONS__
#define __FUNCTIONS__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_STR_LENGTH 255
#define FREE_STRUCT_AND_RETURN_0(structName,ptr) {free##structName(ptr);return 0;}

char* getStrExactName(const char* msg);
char* myGets(char* buffer, int size, FILE* source);
char* getDynStr(char* str);

void	generalArrayFunction(void* arr, int size, int typeSize, void(*func)(void* element));
int		generalMergeArrays(void** dstArr, int* dstSize, const void* arr1, int arr1Size, const void* arr2, int arr2Size, int elementSize);

int		getIntFromUser(int* val, char* message);
int		getDoubleFromUser(double* val, char* message);

void	printIndentation(int count);

#endif // !__FUNCTIONS__

