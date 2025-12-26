#include "MaritimeCompany.h"

static const char* sortOptStr[eNofSortOpt] = {
	"None","Source Code", "Dest Code", "Date" };

int initMaritimeCompany(MaritimeCompany** ppMC) {
	*ppMC = (MaritimeCompany*)calloc(1, sizeof(MaritimeCompany));

	if (!(*ppMC)) {
		printf("Error: Failed to allocate memory for maritime company. Aborting...\n");
		return 0;
	}

	(*ppMC)->name = getStrExactName("Enter company name: ");

	return 1;
}

void freeMaritimeCompany(MaritimeCompany* pMC) {
	if (!pMC) return;

	free(pMC->name);

	if (pMC->journies) {
		if (pMC->journiesCount > 0)
			generalArrayFunction(pMC->journies, pMC->journiesCount, sizeof(Journey), freeJourneyV);
		free(pMC->journies);
	}
	
	if (pMC->ships) {
		if (pMC->shipsCount > 0)
			generalArrayFunction(pMC->ships, pMC->shipsCount, sizeof(Ship), freeShipV);
		free(pMC->ships);
	}

	free(pMC);
}

int addShipToCompany(MaritimeCompany* pMC, const Ship* pShip) {
	if (!pMC || !pShip) return 0;

	Ship* newShipsArr = (Ship*)realloc(pMC->ships, (pMC->shipsCount + 1) * sizeof(Ship));

	if (!newShipsArr) {
		printf("Error: Failed to allocate memory for new ship in the company. Aborting...\n");
		return 0;
	}

	newShipsArr[pMC->shipsCount] = *pShip;

	pMC->ships = newShipsArr;
	pMC->shipsCount++;

	return 1;
}

int	addJourneyToCompany(MaritimeCompany* pMC, const Journey* pJourney) {
	if (!pMC || !pJourney) return 0;

	Journey** newJourniesArr = (Journey**)realloc(pMC->journies, (pMC->journiesCount + 1) * sizeof(Journey*));

	if (!newJourniesArr) {
		printf("Error: Failed to allocate memory for the new jounery. Aborting...\n");
		return 0;
	}

	pMC->journies = newJourniesArr;
	pMC->journies[pMC->journiesCount] = pJourney;
	pMC->journiesCount++;

	pMC->journeySortType = eNone;

	return 1;
}

int removeShipFromCompany(MaritimeCompany* pMC, const Ship* pShip) {
	if (!pMC) return 0;
	if (!pShip) return 1;

	int shipIndex = getShipIndex(pMC, pShip);
	if (shipIndex == -1) return 1;

	pMC->ships[shipIndex] = pMC->ships[pMC->shipsCount - 1];

	Ship* newShipsArr = (Ship*)realloc(pMC->ships, (pMC->shipsCount - 1) * sizeof(Ship));

	if (!newShipsArr) {
		printf("Error: Failed to shrink company ship array. Aborting...\n");
		pMC->ships[shipIndex] = *pShip;
		return 0;
	}

	pMC->shipsCount--;

	return 1;
}

int removeJourneyFromCompany(MaritimeCompany* pMC, const Journey* pJourney) {
	if (!pMC) return 0;
	if (!pJourney) return 1;

	int journeyIndex = getJourneyIndex(pMC, pJourney);

	if (journeyIndex == -1) {
		return 1;
	}

	*pMC->journies[journeyIndex] = *pMC->journies[pMC->journiesCount - 1];

	Journey** newJourniesArr = (Journey**)realloc(pMC->journies, (pMC->journiesCount - 1) * sizeof(Journey*));

	if ((pMC->journiesCount - 1) && !newJourniesArr) {
		printf("Error: Failed to shrink journeys array. Aborting...\n");
		return 0;
	}

	pMC->journies = newJourniesArr;
	pMC->journiesCount--;

	return 1;
}

int isCrewMemberPartOfCompany(const MaritimeCompany* pMC, const CrewMember* pCM) {
	if (!pMC || !pCM) return 0;

	for (int i = 0; i < pMC->shipsCount; i++) {
		if (isCrewMemberAssignedToShip(&pMC->ships[i], pMC)) {
			return 1;
		}
	}
	return 0;
}

int removeCrewMemberFromCompany(const MaritimeCompany* pMC, const CrewMember* pCM) {
	if (!pMC || !pCM) return 0;

	for (int i = 0; i < pMC->shipsCount; i++) {
		if (isCrewMemberAssignedToShip(&pMC->ships[i], pMC)) {
			if (!removeCrewMemberFromShip(&pMC->ships[i], pMC)) {
				printf("Error occured while removing a crew member from the company. Stopping...\n");
				return 0;
			}
		}
	}

	return 1;
}

int getShipIndex(const MaritimeCompany* pMC, const Ship* pShip) {
	if (!pMC || !pShip) return - 1;

	if (pShip) {
		for (int i = 0; i < pMC->shipsCount; i++) {
			if (compareShipsBySN(pShip, &pMC->ships[i]) == 0) {
				return i;
			}
		}
	}

	return -1;
}

int getJourneyIndex(const MaritimeCompany* pMC, const Journey* pJourney) {
	if (!pMC || !pJourney) return -1;

	if (pJourney) {
		for (int i = 0; i < pMC->journiesCount; i++) {
			if (
				compareJourneyBySourceHarborCode(pJourney, pMC->journies[i]) == 0 &&
				compareJourneyByDestHarborCode(pJourney, pMC->journies[i]) == 0 &&
				compareJourneyByDate(&pJourney, pMC->journies[i]) == 0
				) {
				return i;
			}
		}
	}

	return -1;
}

eSortOption getSortTypeFromUser() {
	int opt, ok;

	do {
		printf("1) Origin Harbor Code.\n");
		printf("2) Destination Harbor Code.\n");
		printf("3) Journey Sail date.\n");
		printf("Select sort type (1-%d): ", eDate);
		scanf("%d", &opt);
		getchar();

		ok = opt >= eSourceCode && opt <= eDate;

		if (!ok) {
			printf("Error: Invalid sort type. Try Again...\n");
		}
	} while (!ok);

	return (eSortOption)opt;
}

Traveler* findTravelerInCompanyById(MaritimeCompany* pMC, int travelerId) {
	if (!pMC) return NULL;

	Ship* pShip = NULL;
	Traveler* pTraveler = NULL;

	for (int i = 0; i < pMC->shipsCount; i++) {
		pShip = &pMC->ships[i];

		pTraveler = findTravelerOnShip(pShip, travelerId);
		if (pTraveler) {
			return pTraveler;
		}
	}

	return NULL;
}

CrewMember* findCrewMemberInCompanyById(MaritimeCompany* pMC, int crewMemberId) {
	if (!pMC) return NULL;

	Ship* pShip = NULL;

	for (int i = 0; i < pMC->shipsCount; i++) {
		for (int j = 0; j < pMC->ships[i].crewMembersCount; j++) {
			if (crewMemberId == pMC->ships[i].crewMembers[j].id) {
				return &pMC->ships[i].crewMembers[j];
			}
		}
	}

	printf("Error: Could not find crew member with id %d in the company.\n", crewMemberId);
	return NULL;
}

Ship* findShipBySerialNumber(const MaritimeCompany* pMC, int ssn) {
	if (!pMC) return NULL;

	for (int i = 0; i < pMC->shipsCount; i++) {
		if (pMC->ships[i].serialNumber == ssn)
			return &pMC->ships[i];
	}

	printf("Error: Could not find ship with serial number %d\n", ssn);
	return NULL;
}

Journey* findJourney(const MaritimeCompany* pMC) {
	if (!pMC) return NULL;
	int(*compare)(const void* journey1, const void* journey2) = NULL;

	Journey journey = { 0 };
	Journey* pJourney = &journey;

	switch (pMC->journeySortType) {
		case eSourceCode:
			getHarborCode(journey.sourceHarborCode);
			compare = compareJourneyBySourceHarborCode;
			break;

		case eDestCode:
			getHarborCode(journey.destHarborCode);
			compare = compareJourneyByDestHarborCode;
			break;

		case eDate:
			getCorrectDate(&journey.date);
			compare = compareJourneyByDate;
			break;
	}

	if (!compare) {
		printf("Error: Journies are not currently sorted, cannot perform search. Aborting...\n");
		return NULL;
	}

	Journey** pFoundJourney = bsearch(&pJourney, pMC->journies, pMC->journiesCount, sizeof(Journey*), compare);

	if (!pFoundJourney) {
		printf("Error: Journey not found in company.\n");
		return NULL;
	}
	else {
		return *pFoundJourney;
	}
}

int sortCompanyJournies(MaritimeCompany** pMC) {
	if (!*pMC) return 0;
	if ((*pMC)->journiesCount <= 1) {
		printf("Error: The company doesn't have enough journies to sort. Aborting...\n");
		return 0;
	}

	(*pMC)->journeySortType = getSortTypeFromUser();
	int(*compare)(const void* journey1, const void* journey2) = NULL;

	switch ((*pMC)->journeySortType) {
	case eSourceCode:
		compare = compareJourneyBySourceHarborCode;
		break;
	case eDestCode:
		compare = compareJourneyByDestHarborCode;
		break;
	case eDate:
		compare = compareJourneyByDate;
		break;
	}

	if (!compare) {
		printf("Error: Sort type is not supported. Aborting...\n");
		return 0;
	}

	qsort((*pMC)->journies, (*pMC)->journiesCount, sizeof(Journey*), compare);

	return 1;
}

void printMaritimeCompany(const MaritimeCompany* pMC) {
	if (!pMC) return;
	printf(
		"Maritime Company(Name=\"%s\", shipsCount=%d, journiesCount=%d, sortType=\"%s\")\n",
		pMC->name,
		pMC->shipsCount,
		pMC->journiesCount,
		sortOptStr[pMC->journeySortType]
	);
}

void printMaritimeCompanyDetails(const MaritimeCompany* pMC) {
	if (!pMC) return;
	printMaritimeCompany(pMC);
	
	generalArrayFunction(pMC->ships, pMC->shipsCount, sizeof(Ship), printShipDetailsV);

	generalArrayFunction(pMC->journies, pMC->journiesCount, sizeof(Journey*), printJourneyDetailsV);
}

