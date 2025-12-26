#ifndef __CABIN__
#define __CABIN__

#include <stdio.h>
#include <stdlib.h>
#include "Functions.h"
#include "Traveler.h"
#include "Luggage.h"

#define MAX_CABIN_CAPACITY 3

typedef struct {
	int cabinNumber;
	int isReserved; // 0 - no , 1 - yes

	Traveler* travelers[MAX_CABIN_CAPACITY];
	int travelersCount;


	Luggage** luggage;
	int luggageCount;
} Cabin;

int		initCabin(Cabin** ppCabin);
void	freeCabin(Cabin* pCabin);

int		addTravelerToCabin(Cabin* pCabin, const Traveler* pTraveler);
int		removeTravelerFromCabin(Cabin* pCabin, const Traveler* pTraveler);

int		addLuggageToCabin(Cabin* pCabin, const Luggage* pLuggage);
int		removeLuggageFromCabin(Cabin* pCabin, const Luggage* pLuggage);

int		isReserved(Cabin* pCabin);
int		isCabinFull(Cabin* pCabin);
int		isLuggageInCabin(Cabin* pCabin, const Luggage* pLuggage);

void	printCabin(const Cabin* pCabin);
void	printCabinDetailsV(void* cabinPtr);

#endif //!__CABIN__