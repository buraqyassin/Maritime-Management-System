#ifndef __HARBOR__
#define __HARBOR__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "Functions.h"

#define HARBOR_CODE_LENGTH 5

typedef struct {
	char* name;
	char* country;
	char  code[HARBOR_CODE_LENGTH + 1];
	char* coordinate;
} Harbor;

int		initHarbor(Harbor** ppHarbor);
void	freeHarbor(Harbor* pHarbor);
void	freeHarborV(const void* val);

void	getHarborCode(char* code);

int		compareHarborsByCode(const Harbor* p1, const Harbor* p2);

void	printHarbor(const Harbor* pHarbor);
void	printHarborV(const void* val);
#endif //!__HARBOR__