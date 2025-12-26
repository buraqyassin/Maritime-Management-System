#include "Meal.h"

int initMeal(Meal* pMeal) {
    char* s;

    getIntFromUser(&pMeal->mealId, "Enter meal id: ");
    pMeal->mealType = getMealType();

    s = getStrExactName("Enter meal description: ");
    strcpy(pMeal->description, s);
    free(s);

    getIntFromUser(&pMeal->amount, "Enter amount (units): ");
    getDoubleFromUser(&pMeal->price, "Enter price per unit: ");
    
    return 1;
}

void freeMeal(Meal* pMeal) {
    if (pMeal) return;

    free(pMeal);
}

void printMeal(const Meal* pMeal) {
    if (!pMeal) return;

    printf(
        "Meal(id=%d, mealType='%s', amount=%d, price=%.2lf, description='%s')\n",
        pMeal->mealId,
        pMeal->mealType == BREAKFAST
            ? "Breakfast"
            : pMeal->mealType == LUNCH
                ? "Lunch"
                : "Dinner",
        pMeal->amount,
        pMeal->price,
        pMeal->description
    );
}

MealType getMealType() {
    int ok, option;
    do {
        printf("Available meal types:\n");
        printf("1) Breakfast\n");
        printf("2) Lunch\n");
        printf("3) Dinner\n");
        printf("Select meal type (1-3): ");
        scanf(" %d", &option);
        getchar();
        ok = option >= 1 && option <= 3;
        if (!ok)
            printf("Error: invalid input, try again...\n");
    } while (!ok);

    return (MealType)(option - 1);
}

double calculateMealCost(const Meal* pMeal) {
    if (!pMeal) return 0.0;

    return pMeal->price * pMeal->amount;
}

int updateMealPrice(Meal* pMeal, double newPrice) {
    if (!pMeal) return 0;

    pMeal->price = newPrice;
    return 1;
}