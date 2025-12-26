#include "Ship.h"

int initShip(Ship** ppShip) {
	*ppShip = (Ship*)calloc(1, sizeof(Ship));

	if (!(*ppShip)) {
		printf("Error: Failed to allocate memory for ship. Aborting...\n");
		return 0;
	}

	getShipSNFromUser(&((*ppShip)->serialNumber));

	return 1;
}

void freeShip(Ship* pShip) {
	if (!pShip) return;

	if (pShip->travelers) {
		if (pShip->travelersCount > 0) {
			for (int i = pShip->travelersCount - 1; i >= 0; i--) {
				freeTraveler(&(pShip->travelers[i]));
			}
		}
		free(pShip->travelers); 
	}
	
	if (pShip->crewMembers) {
		if (pShip->crewMembersCount > 0) {
			for (int i = pShip->crewMembersCount - 1; i >= 0; i--) {
				freeCrewMember(&(pShip->crewMembers[i]));
			}
		}
		free(pShip->crewMembers);
	}

	free(pShip);
}

void freeShipV(void* pShip) {
	if (!pShip) return;
	Ship* temp = (Ship*)pShip;
	freeShip(temp);
}

int getShipSNFromUser(int* pSN) {
	int ok;

	do {
		printf("Enter Ship Serial Number (SSN): ");
		scanf("%d", pSN);

		ok = *pSN >= MIN_SERIAL_NUMBER && *pSN <= MAX_SERIAL_NUMBER;

		if (!ok) {
			printf("Invalid serial number. Please enter a number in the range (%d-%d)\n", MIN_SERIAL_NUMBER, MAX_SERIAL_NUMBER);
		}
	} while (!ok);

	return 1;
}

int addCabinToShip(Ship* pShip, const Cabin* pCabin) {
	if (!pShip || !pCabin) return 0;

	if (pShip->cabinsCount >= CABIN_NUMBER_PER_SHIP) {
		printf("Error: Cannot add more cabins to the ship. Aborting...\n");
		return 0;
	}

	Cabin* temp = findCabinByNumber(pShip, pCabin->cabinNumber);

	if (temp) {
		printf("Error: Cabin number %d already exists. Aborting...\n");
		return 0;
	}

	pShip->cabins[pShip->cabinsCount] = *pCabin;
	pShip->cabinsCount++;

	return 1;
}

int addTravelerToShip(const Ship* pShip, const Traveler* pTraveler) {
	if (!pShip || !pTraveler) return 0;

	Cabin* pCabin = getCabinFromUser(pShip);

	if (!pCabin) {
		return 0;
	}

	if (addTravelerToCabin(pCabin, pTraveler) == 0) {
		printf("Error: Failed to add traveler to cabin. Aborting...\n");
		return 0;
	}

	if (addTravelerToShipTravelerArr(pShip, pTraveler) == 0) {
		printf("Error: Failed to add traveler to ship. Reverting Changes...\n");
		removeTravelerFromCabin(pCabin, pTraveler);
		return 0;
	}

	assignCabinToTicket(pTraveler->ticket, pCabin);

	return 1;
}

int addTravelerToShipTravelerArr(Ship* pShip, const Traveler* pTraveler) {
	if (!pShip || !pTraveler) return 0;

	Traveler* travelersArr = (Traveler*)realloc(pShip->travelers, (pShip->travelersCount + 1) * sizeof(Traveler));

	if (!travelersArr) {
		printf("Error: Failed to allocate memory for new traveler. Aborting...\n");
		return 0;
	}

	travelersArr[pShip->travelersCount] = *pTraveler;
	pShip->travelers = travelersArr;
	pShip->travelersCount++;

	return 1;
}

int removeTravelerFromShip(Ship* pShip, const Traveler* pTraveler) {
	if (!pShip || !pTraveler) return 0;

	int travelerIndex = 0;
	for (int travelerIndex = pShip->travelersCount; travelerIndex >= 0; travelerIndex--) {
		if (pShip->travelers[travelerIndex].id == pTraveler->id) {
			break;
		}
	}

	if (travelerIndex < 0) {
		return 1;
	}

	Ticket* pTicket = pTraveler->ticket;
	Cabin* pCabin = pTicket->cabin;

	if (!pCabin) {
		printf("Error: Traveler belong to an unknown cabin. Aborting...\n");
		return 0;
	}

	if (!removeTravelerFromCabin(pTicket->cabin, pTraveler)) {
		printf("Error: Failed removing traveler from cabin %d. Aborting...\n", pCabin->cabinNumber);
		return 0;
	}
	
	pShip->travelers[travelerIndex] = pShip->travelers[pShip->travelersCount - 1];

	Traveler* newTravelersArr = (Traveler*)realloc(pShip->travelers, (pShip->travelersCount - 1) * sizeof(Traveler));

	if ((pShip->travelersCount - 1) && !newTravelersArr) {
		printf("Error: Failed to resize travelers array. Aborting...\n");
		addTravelerToCabin(pTicket->cabin, pTraveler);
		return 0;
	}

	pShip->travelers = newTravelersArr;
	pShip->travelersCount--;

	return 1;
}

Cabin* findNextAvailableCabin(const Ship* pShip) {
	if (!pShip) return NULL;

	for (int i = 0; i < pShip->cabinsCount; i++) {
		if (
			!pShip->cabins[i].isReserved &&
			CABIN_NUMBER_PER_SHIP - pShip->cabins[i].travelersCount > 0
			) {
			return &(pShip->cabins[i]);
		}
	}

	return NULL;
}

Cabin* findCabinByNumber(const Ship* pShip, int cabinNumber) {
	if (!pShip) return NULL;

	for (int i = 0; i < pShip->cabinsCount; i++) {
		if (pShip->cabins[i].cabinNumber == cabinNumber) {
			return &(pShip->cabins[i]);
		}
	}

	return NULL;
}

Traveler* findTravelerOnShip(const Ship* pShip, int travelerId) {
	if (!pShip) return NULL;

	for (int i = 0; i < pShip->travelersCount; i++) {
		if (pShip->travelers[i].id == travelerId) {
			return &pShip->travelers[i];
		}
	}

	return NULL;
}

int compareShipsBySN(Ship* pShip1, Ship* pShip2) {
	if (!pShip1 && !pShip2) {
		return 0;
	}
	else if (!pShip1) {
		return -1;
	}
	else if (!pShip2) {
		return 1;
	}

	return pShip1->serialNumber - pShip2->serialNumber;
}

int addCrewMemberToShip(Ship* pShip, const CrewMember* pCrewMember) {
	if (!pShip || !pCrewMember) return 0;

	CrewMember* newCrewMembersArr = (CrewMember*)realloc(pShip->crewMembers, (pShip->crewMembersCount + 1) * sizeof(CrewMember));

	if (!newCrewMembersArr) {
		printf("Error: Failed to resize crew members array. Aborting...\n");
		return 0;
	}

	newCrewMembersArr[pShip->crewMembersCount] = *pCrewMember;
	pShip->crewMembers = newCrewMembersArr;
	pShip->crewMembersCount++;
}

int removeCrewMemberFromShip(Ship* pShip, const CrewMember* pCrewMember) {
	if (!pShip) return 0;
	if (!pCrewMember) return 1;

	int index;
	for (index = 0; index < pShip->crewMembersCount; index++) {
		if (pShip->crewMembers[index].id == pCrewMember->id) {
			break;
		}
	}

	CrewMember* pTemp = &pShip->crewMembers[pShip->crewMembersCount - 1];
	pShip->crewMembers[index] = *pTemp;

	CrewMember* newCrewMembersArr = (CrewMember*)realloc(pShip->crewMembers, (pShip->crewMembersCount - 1) * sizeof(CrewMember*));

	if ((pShip->crewMembersCount - 1) && !newCrewMembersArr) {
		printf("Error: Failed to shrink crew members array. Aborting...\n");
		pShip->crewMembers[index] = *pCrewMember;
		return 0;
	}

	pShip->crewMembers = newCrewMembersArr;
	pShip->crewMembersCount--;
	return 1;
}

int isCrewMemberAssignedToShip(const Ship* pShip, const CrewMember* pCM) {
	if (!pShip || !pCM) return 0;
	for (int i = 0; i < pShip->crewMembersCount; i++) {
		if (pShip->crewMembers[i].id == pCM->id) {
			return 1;
		}
	}

	return 0;
}

int isLuggageOnShip(const Ship* pShip, const Luggage* pLuggage) {
	if (!pShip || !pLuggage) return 0;

	for (int i = 0; i < pShip->cabinsCount; i++) {
		if (isLuggageInCabin(&pShip->cabins[i], pLuggage)) {
			return 1;
		}
	}

	return 0;
}

Cabin* getCabinFromUser(const Ship* pShip) {
	if (!pShip) return NULL;

	int option, ok;
	Cabin* pCabin;

	do {
		printf("1) Add Traveler to an existing cabin.\n2) Add Traveler to a new cabin.\nSelect option (1-2): ");

		scanf("%d", &option);

		ok = option == 1 || option == 2;

		if (!ok) {
			printf("Error: Invalid option selected. Try again...\n");
		}
	} while (!ok);

	// Add traveler to an existing room
	if (option == 1) {
		printf("Please enter cabin number: ");
		scanf("%d", &option);

		pCabin = findCabinByNumber(pShip, option);

		if (!pCabin) {
			printf("Error: Failed to find a cabin no. %d. Aborting....\n", option);
			return NULL;
		}

		if (isCabinFull(pCabin)) {
			printf("Error: Cabin no. %d is at full capacity. Aborting...\n", option);
			return NULL;
		}
	}
	// Add traveler to a new cabin
	else {
		pCabin = findNextAvailableCabin(pShip);

		if (!pCabin) {
			printf("Error: There are no available cabins. Aborting....\n");
			return NULL;
		}
	}

	return pCabin;
}

int getReservedCabinsCount(const Ship* pShip) {
	if (!pShip) return 0;
	int count = 0;

	for (int i = 0; i < pShip->cabinsCount; i++) {
		if (pShip->cabins[i].isReserved) count++;
	}

	return count;
}

void printShip(const Ship* pShip) {
	if (!pShip) return
		;
	printf(
		"Ship(SSN=%d, ocupiedCabinsCount=%d/%d, travelersCount=%d, crewMembersCount=%d)\n",
		pShip->serialNumber,
		getReservedCabinsCount(pShip),
		pShip->cabinsCount,
		pShip->travelersCount,
		pShip->crewMembersCount
	);
}

void printShipDetailsV(const void* val) {
	if (!val) return;
	const Ship* pShip = (Ship*)val;

	printf("\n");
	printShip(pShip);

	generalArrayFunction(pShip->crewMembers, pShip->crewMembersCount, sizeof(CrewMember), printCrewMemberV);
	printf("\n");

	generalArrayFunction(pShip->cabins, pShip->cabinsCount, sizeof(Cabin), printCabinDetailsV);
	printf("\n");
}