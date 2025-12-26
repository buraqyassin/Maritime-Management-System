#include "Cabin.h"

int initCabin(Cabin** ppCabin) {
	*ppCabin = (Cabin*)calloc(1, sizeof(Cabin));
	if (!(*ppCabin)) return 0;

	(*ppCabin)->isReserved = 0;

	getIntFromUser(&(*ppCabin)->cabinNumber, "Enter cabin number:");

	return 1;
}

void freeCabin(Cabin* pCabin) {
	if (!pCabin) return;

	if (pCabin->travelers) {
		for (int i = 0; i < pCabin->travelersCount; i++) {
			removeTravelerFromCabin(pCabin, &(pCabin->travelers[i]));
		}
	}

	// Not freeing the luggage here because it's connected to the traveler struct
	if (pCabin->luggage) free(pCabin->luggage);

	free(pCabin);
}

int addTravelerToCabin(Cabin* pCabin, const Traveler* pTraveler) {
	if (!pCabin || !pTraveler) return 0;

	if (isCabinFull(pCabin)) {
		printf("Error: Cabin is full. Aborting...\n");
		return 0;
	}

	Luggage* temp = pTraveler->luggageHead;

	while (temp != NULL) {
		if (!addLuggageToCabin(pCabin, temp)) {
			printf("Error: Failed adding luggage to cabin. Aborting...\n");
			while (temp != NULL) {
				removeLuggageFromCabin(pCabin, temp);
				temp = temp->prev;
			}

			break;
		}
		temp = temp->next;
	}

	pCabin->travelers[pCabin->travelersCount] = pTraveler;
	pCabin->isReserved = 1;
	pCabin->travelersCount++;
	return 1;
}

int removeTravelerFromCabin(Cabin* pCabin, const Traveler* pTraveler) {
	if (!pCabin) {
		return 0;
	}

	if (!pTraveler) {
		return 1;
	}

	int travelerIndex;
	for (travelerIndex = pCabin->travelersCount - 1; travelerIndex >= 0; travelerIndex--) {
		if (pCabin->travelers[travelerIndex]->id == pTraveler->id) {
			break;
		}
	}

	if (travelerIndex < 0) {
		return 1;
	}

	Luggage* temp = pTraveler->luggageHead;

	while (temp != NULL) {
		if (!removeLuggageFromCabin(pCabin, temp)) {
			return 0;
		}
		temp = temp->next;
	}

	pCabin->travelers[travelerIndex] = pCabin->travelers[pCabin->travelersCount - 1];
	pCabin->travelersCount--;

	if (--pCabin->travelersCount < 1) {
		pCabin->isReserved = 0;
	}

	return 1;
}

int addLuggageToCabin(Cabin* pCabin, const Luggage* pLuggage) {
	if (!pCabin || !pLuggage) {
		return 0;
	}

	Luggage** newLuggageArr = (Luggage**)realloc(pCabin->luggage, (pCabin->luggageCount + 1) * sizeof(Luggage*));

	if (!newLuggageArr) {
		printf("Error: Failed to resize luggage array. Aborting...\n");
		return 0;
	}

	newLuggageArr[pCabin->luggageCount] = pLuggage;
	pCabin->luggage = newLuggageArr;
	pCabin->luggageCount++;
	return 1;
}

int removeLuggageFromCabin(Cabin* pCabin, const Luggage* pLuggage) {
	if (!pCabin) return 0;
	if (!pLuggage) return 1;

	int i;
	for (i = pCabin->luggageCount - 1; i >= 0; i--) {
		if (pCabin->luggage[i]->id == pLuggage->id) {
			break;
		}
	}
	if (i < 0) {
		return 1;
	}

	pCabin->luggage[i] = pCabin->luggage[pCabin->luggageCount - 1];

	Luggage** newLuggageArr = (Luggage**)realloc(pCabin->luggage, (pCabin->luggageCount - 1) * sizeof(Luggage*));

	if ((pCabin->luggageCount-1) && !newLuggageArr) {
		printf("Error: Failed to resize luggage array. Aborting...\n");
		pCabin->luggage[i] = pLuggage;
		return 0;
	}

	pCabin->luggage = newLuggageArr;
	pCabin->luggageCount--;
	return 1;
}

int isReserved(Cabin* pCabin) {
	return pCabin->isReserved;
}

int isCabinFull(Cabin* pCabin) {
	return pCabin->travelersCount >= MAX_CABIN_CAPACITY;
}

int isLuggageInCabin(Cabin* pCabin, const Luggage* pLuggage) {
	for (int i = 0; i < pCabin->luggageCount; i++) {
		if (pCabin->luggage[i]->id == pLuggage->id) {
			return 1;
		}
	}
	return 0;
}

void printCabin(const Cabin* pCabin) {
	printf(
		"Cabin(number=%d, isReserved=%s, travelersCount=%d, luggageCount=%d)\n",
		pCabin->cabinNumber,
		pCabin->isReserved == 1 ? "True" : "False",
		pCabin->travelersCount,
		pCabin->luggageCount
		);	
}

void printCabinDetailsV(void* cabinPtr) {
	const Cabin* pCabin = (Cabin*)cabinPtr;

	printCabin(pCabin);
	for (int i = 0; i < pCabin->travelersCount; i++) {
		printTravelerDetailsV(pCabin->travelers[i]);
	}
	printf("\n");
}
