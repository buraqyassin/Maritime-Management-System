#ifndef __MEAL__
#define __MEAL__

#include <stdio.h>
#include <stdlib.h>
#include "Functions.h"

typedef enum {
    BREAKFAST,
    LUNCH,
    DINNER,
    NoMealType
} MealType;

typedef struct {
    int mealId;
    MealType mealType;
    double price;
    int amount;
    char description[MAX_STR_LENGTH];
} Meal;

int      initMeal(Meal* pMeal);
void     freeMeal(Meal* pMeal);

MealType getMealType();
double   calculateMealCost(const Meal* pMeal);
int      updateMealPrice(Meal* pMeal, double newPrice);

void     printMeal(const Meal* pMeal);

#endif //!__MEAL__