#include "TextFileManager.h"

int initHarborManagerFromTxtFile(HarborManager** pManager, const char* fileName) {
	*pManager = (HarborManager*)calloc(1, sizeof(HarborManager));

	if (!(*pManager)) {
		printf("Error: Failed to allocate memory for harbor manager. Aborting...\n");
		return 0;
	}

	FILE* fp = fopen(fileName, "r");

	if (!fp) {
		printf("Error: Failed to open harbor manager file '%s'. Aborting...\n", fileName);
		freeHarborManager(*pManager);
		return 0;
	}

	if (!L_init(&(*pManager)->harbors)) {
		printf("Error: Failed to initialize harbors list. Aborting...\n");
		freeHarborManager(*pManager);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	int harborsCount;
	fscanf(fp, "%d", &harborsCount);
	fgetc(fp);

	Harbor* pHarbor = NULL;

	for (int i = 0; i < harborsCount; i++) {
		if (!initHarborFromTxtFile(&pHarbor, fp)) {
			printf("Error: Failed to load harbor from text file. Aborting...\n");
			freeHarborManager(*pManager);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		addHarbor(*pManager, pHarbor);
		pHarbor = NULL;
	}

	fclose(fp);
	return 1;
}

int initHarborFromTxtFile(Harbor** pHarbor, FILE* fp) {
	char temp[MAX_STR_LENGTH];

	*pHarbor = (Harbor*)malloc(sizeof(Harbor));
	if (!pHarbor) FREE_STRUCT_AND_RETURN_0(Harbor, *pHarbor);

	myGets(temp, MAX_STR_LENGTH, fp);
	(*pHarbor)->name = getDynStr(temp);

	myGets(temp, MAX_STR_LENGTH, fp);
	(*pHarbor)->country = getDynStr(temp);

	myGets(temp, MAX_STR_LENGTH, fp);
	(*pHarbor)->coordinate = getDynStr(temp);

	myGets((*pHarbor)->code, HARBOR_CODE_LENGTH +1, fp);
	fgetc(fp);

	return 1;
}

int	initMaritimeCompanyFromTxtFile(MaritimeCompany** pComp, const char* fileName) {
	char temp[MAX_STR_LENGTH];
	int option;
	Ship* pShip = NULL;
	Journey* pJourney = NULL;
	*pComp = (MaritimeCompany*)calloc(1, sizeof(MaritimeCompany));

	if (!(*pComp)) {
		printf("Error: Failed to allocate memory for maritime company. Aborting...\n");
		return 0;
	}

	FILE* fp = fopen(fileName, "r");

	if (!fp) {
		printf("Error: Failed to open file '%s' for reading. Aborting...\n", fileName);
		freeMaritimeCompany(*pComp);
		return 0;
	}

	myGets(temp, MAX_STR_LENGTH, fp);
	(*pComp)->name = getDynStr(temp);
	
	fscanf(fp, "%d", &(*pComp)->shipsCount);
	fgetc(fp);

	(*pComp)->ships = (Ship*)calloc((*pComp)->shipsCount, sizeof(Ship));
	if (!(*pComp)->ships) {
		printf("Error: Failed to allocate memory for ships. Aborting...\n");
		freeMaritimeCompany(*pComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	
	for (int i = 0; i < (*pComp)->shipsCount; i++) {
		if (!initShipFromTxtFile(&pShip, fp)) {
			printf("Error: Failed reading ship from text file. Aborting...\n");
			freeMaritimeCompany(*pComp);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		(*pComp)->ships[i] = *pShip;
	}

	fscanf(fp, "%d", &(*pComp)->journiesCount);
	fgetc(fp);

	(*pComp)->journies = (Journey**)calloc((*pComp)->journiesCount, sizeof(Journey*));
	if (!(*pComp)->journies) {
		printf("Error: Failed allocating memory for journies. Aborting...\n");
		freeMaritimeCompany(*pComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	
	for (int i = 0; i < (*pComp)->journiesCount; i++) {
		if (!initJourneyFromTxtFile(&pJourney, fp,*pComp)) {
			printf("Error: Failed reading journey from text file. Aborting...\n");
			freeMaritimeCompany(*pComp);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		(*pComp)->journies[i] = pJourney;
	}

	fscanf(fp, "%d", &option);
	fgetc(fp);
	(*pComp)->journeySortType = (eSortOption)option;


	fclose(fp);
	return 1;
}

int initShipFromTxtFile(Ship** pShip, FILE* fp) {
	Traveler* pTraveler = NULL;
	CrewMember* pCM = NULL;
	Cabin* pCabin = NULL;

	*pShip = (Ship*)calloc(1, sizeof(Ship));
	if (!pShip) {
		printf("Error: Failed to allocate memory for ship. Aborting...\n");
		return 0;
	}
	
	fscanf(fp, "%d", &(*pShip)->serialNumber);
	fgetc(fp);

	fscanf(fp, "%d", &(*pShip)->travelersCount);
	fgetc(fp);

	if ((*pShip)->travelersCount > 0) {
		(*pShip)->travelers = (Traveler*)calloc((*pShip)->travelersCount, sizeof(Traveler));
		if (!(*pShip)->travelers) {
			printf("Error: Failed to allocate memory for travelers. Aborting...\n");
			freeShip(*pShip);
			return 0;
		}

		for (int i = 0; i < (*pShip)->travelersCount; i++) {
			if (!initTravelerFromTxtFile(&pTraveler, fp)) {
				printf("Error: Failed to load traveler from text file. Aborting...\n");
				freeShip(*pShip);
				return 0;
			}
			(*pShip)->travelers[i] = *pTraveler;
		}
	}

	fscanf(fp, "%d", &(*pShip)->cabinsCount);
	fgetc(fp);

	for (int i = 0; i < (*pShip)->cabinsCount; i++) {
		if (!initCabinFromTxtFile(&pCabin, fp,*pShip)) {
			printf("Error: Failed to load cabin from text file. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
		}

		(*pShip)->cabins[i] = *pCabin;
	}

	fscanf(fp, "%d", &(*pShip)->crewMembersCount);
	fgetc(fp);

	if ((*pShip)->crewMembersCount > 0) {
		(*pShip)->crewMembers = (CrewMember*)calloc((*pShip)->crewMembersCount, sizeof(CrewMember));
		if (!(*pShip)->crewMembers) {
			printf("Error: Failed to allocate memory for crew members. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
		}

		for (int i = 0; i < (*pShip)->crewMembersCount; i++) {
			if (!initCrewMemberFromTxtFile(&pCM, fp)) {
				printf("Error: Failed to load traveler from text file. Aborting...\n");
				FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
			}
			(*pShip)->crewMembers[i] = *pCM;
		}
	}

	return 1;
}

int initCabinFromTxtFile(Cabin** pCabin, FILE* fp, Ship* pShip) {
	Traveler* pTraveler = NULL;
	Luggage* pLuggage = NULL;
	int id;
	int luggageCount = 0;

	*pCabin = (Cabin*)calloc(1, sizeof(Cabin));
	if (!pCabin) return 0;

	fscanf(fp, "%d", &(*pCabin)->cabinNumber);
	fgetc(fp);

	fscanf(fp, "%d", &(*pCabin)->isReserved);
	fgetc(fp);

	fscanf(fp, "%d", &(*pCabin)->luggageCount);
	fgetc(fp);

	if ((*pCabin)->luggageCount > 0) {
		(*pCabin)->luggage = (Luggage**)calloc((*pCabin)->luggageCount, sizeof(Luggage*));
		if (!(*pCabin)->luggage) FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);
	}
	

	fscanf(fp, "%d", &(*pCabin)->travelersCount);
	fgetc(fp);

	// Expect to read traveler ids, look them up in the company and then assign them
	// Also, since luggage was loaded during initTraveler - read it from the traveler struct
	for (int i = 0; i < (*pCabin)->travelersCount; i++) {
		fscanf(fp, "%d", &id);
		fgetc(fp);

		pTraveler = findTravelerOnShip(pShip, id);
		if (!pTraveler) FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);

		(*pCabin)->travelers[i] = pTraveler;

		pLuggage = pTraveler->luggageHead;
		while (pLuggage != NULL) {
			(*pCabin)->luggage[luggageCount] = pLuggage;
			luggageCount++;
			pLuggage = pLuggage->next;
		}
	}

	return 1;
}

int initTravelerFromTxtFile(Traveler** pTraveler, FILE* fp) {
	*pTraveler = (Traveler*)calloc(1, sizeof(Traveler));
	if (!(*pTraveler)) return 0;


	fscanf(fp, "%d", &(*pTraveler)->id);
	fgetc(fp);
	fscanf(fp, "%d", &(*pTraveler)->age);
	fgetc(fp);

	char temp[MAX_STR_LENGTH];
	myGets(temp, MAX_STR_LENGTH, fp);
	(*pTraveler)->name = getDynStr(temp);

	Luggage* pLuggage = NULL;
	Luggage* prev = NULL;

	int luggageCount;
	fscanf(fp, "%d", &luggageCount);
	fgetc(fp);

	for (int i = 0; i < luggageCount; i++) {
		if (!initLuggageFromTxtFile(&pLuggage, fp, *pTraveler)) {
			printf("Error: Failed reading luggage from text file...\n");
			FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);
		}
		pLuggage->prev = prev;

		if (prev) {
			prev->next = pLuggage;
		} else {
			(*pTraveler)->luggageHead = pLuggage;
		}
		prev = pLuggage;
	}

	Meal* pMeal = &(*pTraveler)->meal;
	if (!initMealFromTxtFile(&pMeal, fp)) FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);

	return 1;
}

int initJourneyFromTxtFile(Journey** pJourney, FILE* fp,const MaritimeCompany* pMC) {
	Ship* pShip = NULL;
	Ticket* pTicket = NULL;
	int sn;

	*pJourney = (Journey*)calloc(1, sizeof(Journey));
	if (!(*pJourney)) return 0;
	
	fscanf(fp, "%d", &(*pJourney)->id);
	fgetc(fp);

	fscanf(fp, "%d", &sn);
	fgetc(fp);

	pShip = findShipBySerialNumber(pMC, sn);
	if (!pShip) FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
	(*pJourney)->ship = pShip;


	myGets((*pJourney)->sourceHarborCode, HARBOR_CODE_LENGTH + 1, fp);
	fgetc(fp);
	myGets((*pJourney)->destHarborCode, HARBOR_CODE_LENGTH + 1, fp);
	fgetc(fp);

	fscanf(fp, "%d##%d##%d",
		&(*pJourney)->date.day,
		&(*pJourney)->date.month,
		&(*pJourney)->date.year
	);

	
	fscanf(fp, "%d", &(*pJourney)->ticketsCount);
	fgetc(fp);

	if ((*pJourney)->ticketsCount > 0) {
		(*pJourney)->tickets = (Ticket**)calloc((*pJourney)->ticketsCount, sizeof(Ticket*));
		if (!(*pJourney)->tickets) {
			printf("Error: Failed to allocate memory for tickets. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
		}

		for (int i = 0; i < (*pJourney)->ticketsCount; i++) {
			if (!initTicketFromTxtFile(&pTicket, fp, *pJourney, pMC)) {
				printf("Error: failed to read journey ticket from text file.\n");
				FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
			}

			(*pJourney)->tickets[i] = pTicket;
		}
	}
	return 1;
}

int initTicketFromTxtFile(Ticket** pTicket, FILE* fp, const Journey* pJourney, const MaritimeCompany* pMC) {
	int id, shipSn;
	Traveler* pTraveler = NULL;
	Cabin* pCabin = NULL;
	
	*pTicket = (Ticket*)calloc(1, sizeof(Ticket));
	if (!(*pTicket)) return 0;
	(*pTicket)->journey = pJourney;
	
	fscanf(fp, "%d", &(*pTicket)->ticketNumber);
	fgetc(fp);

	fscanf(fp, "%d", &(*pTicket)->price);
	fgetc(fp);

	fscanf(fp, "%d", &id);
	fgetc(fp);

	// If there is no traveler connected to the ticket - skip
	if (id != -1) {
		pTraveler = findTravelerInCompanyById(pMC, id);

		if (!pTraveler) FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

		(*pTicket)->traveler = pTraveler;
		pTraveler->ticket = *pTicket;

		pCabin = (*pTicket)->cabin;

	}

	fscanf(fp, "%d %d", &shipSn, &id);
	fgetc(fp);

	if (id != -1) {
		Ship* pShip = findShipBySerialNumber(pMC, shipSn);
		if (!pShip) FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

		Cabin* pCabin = findCabinByNumber(pShip, id);
		if (!pCabin) {
			printf("Error: Could not find cabin number %d\n", id);
			FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);
		}

		(*pTicket)->cabin = pCabin;
	}

	return 1;
}

int initCrewMemberFromTxtFile(CrewMember** pCM, FILE* fp) {
	*pCM = (CrewMember*)malloc(sizeof(CrewMember));
	if (!(*pCM)) return 0;

	myGets((*pCM)->name, NAME_LENGTH, fp);

	fscanf(fp, "%d", &(*pCM)->id);
	fgetc(fp);

	myGets((*pCM)->role, ROLE_LENGTH, fp);

	fscanf(fp, "%d", &(*pCM)->age);
	fgetc(fp);

	return 1;
}

int initMealFromTxtFile(Meal** pMeal, FILE* fp) {
	if (!(*pMeal) || !fp) return 0;
	char temp[MAX_STR_LENGTH];

	fscanf(fp, "%d", &(*pMeal)->mealId);
	fgetc(fp);
	fscanf(fp, "%d", (int*)&(*pMeal)->mealType);
	fgetc(fp);
	fscanf(fp, "%lf", &(*pMeal)->price);	
	fgetc(fp);
	fscanf(fp, "%d", &(*pMeal)->amount);
	fgetc(fp);

	myGets(&(*pMeal)->description, MAX_STR_LENGTH, fp);

	return 1;
}

int initLuggageFromTxtFile(Luggage** pLuggage, FILE* fp, const Traveler* pTraveler) {
	*pLuggage = (Luggage*)calloc(1,sizeof(Luggage));
	if (!(*pLuggage)) return 0;

	fscanf(fp, "%d", &(*pLuggage)->id);
	fgetc(fp);

	fscanf(fp, "%lf", &(*pLuggage)->weight);

	(*pLuggage)->owner = pTraveler;

	return 1;
}

//-------------------------------------------------------------------------------------------------------
int saveHarborManagerToTxtFile(HarborManager* pManager, const char* fileName) {
	if (!pManager) return 0;

	FILE* fp = fopen(fileName, "w");
	if (!fp) {
		printf("Error: Failed to open file '%s' for writing. Aborting...\n", fileName);
		return 0;
	}
	int harborsCount = getNumberOfHarbors(pManager);

	fprintf(fp, "%d\n", harborsCount);

	NODE* pNode = pManager->harbors.head.next;
	while (pNode != NULL) {
		if (!saveHarborToTxtFile(pNode->key, fp)) {
			printf("Error: Failed to write harbor to text file. Aborting...\n");
			return 0;
		}
		pNode = pNode->next;
	}

	fclose(fp);
	return 1;
}

int saveMaritimeCompanyToTxtFile(const MaritimeCompany* pComp, const char* fileName) {
	if (!pComp) return 0;

	FILE* fp = fopen(fileName, "w");
	if (!fp) {
		printf("Error: Failed opening file '%s' for writing. Aborting...\n", fileName);
		return 0;
	}

	fprintf(fp, "%s\n", pComp->name);
	fprintf(fp, "%d\n", pComp->shipsCount);

	for (int i = 0; i < pComp->shipsCount; i++) {
		if (!saveShipToTxtFile(&pComp->ships[i], fp)) {
			printf("Error: Failed writing ship to text file. Aborting...\n");
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}
	}

	fprintf(fp, "%d\n", pComp->journiesCount);

	for (int i = 0; i < pComp->journiesCount; i++) {
		if (!saveJourneyToTxtFile(pComp->journies[i], fp)) {
			printf("Error: Failed writing journies to text file. Aborting...\n");
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}
	}

	fprintf(fp, "%d", pComp->journeySortType);

	fclose(fp);
	return 1;
}

int saveHarborToTxtFile(Harbor* pHarbor, FILE* fp) {
	if (!pHarbor) return 0;

	fprintf(fp, "%s\n", pHarbor->name);
	fprintf(fp, "%s\n", pHarbor->country);
	fprintf(fp, "%s\n", pHarbor->coordinate);
	fprintf(fp, "%s\n", pHarbor->code);
	return 1;
}

int saveShipToTxtFile(const Ship* pS, FILE* fp) {
	if (!pS) return 0;

	fprintf(fp, "%d\n", pS->serialNumber);

	fprintf(fp, "%d\n", pS->travelersCount);
	for (int i = 0; i < pS->travelersCount; i++) {
		if (!saveTravelerToTxtFile(&pS->travelers[i], fp)) {
			printf("Error: Failed writing traveler to text file. Aborting...\n");
			return 0;
		}
	}

	fprintf(fp, "%d\n", pS->cabinsCount);
	for (int i = 0; i < pS->cabinsCount; i++) {
		if (!saveCabinToTxtFile(&pS->cabins[i], fp)) {
			printf("Error: Failed writing cabin to text file. Aborting...\n");
			return 0;
		}
	}

	fprintf(fp, "%d\n", pS->crewMembersCount);
	for (int i = 0; i < pS->crewMembersCount; i++) {
		if (!saveCrewMemberToTxtFile(&pS->crewMembers[i], fp)) {
			printf("Error: Failed writing crew member to text file. Aborting...\n");
			return 0;
		}
	}

	return 1;
}

int saveCabinToTxtFile(const Cabin* pCabin, FILE* fp) {
	if (!pCabin) return 0;

	fprintf(fp, "%d\n", pCabin->cabinNumber);
	fprintf(fp, "%d\n", pCabin->isReserved);
	fprintf(fp, "%d\n", pCabin->luggageCount);
	fprintf(fp, "%d\n", pCabin->travelersCount);

	for (int i = 0; i < pCabin->travelersCount; i++) {
		fprintf(fp, "%d\n", pCabin->travelers[i]->id);
	}
	return 1;
}

int saveJourneyToTxtFile(const Journey* pJ, FILE* fp) {
	if (!pJ) return 0;

	Ticket* pTicket = NULL;

	fprintf(fp, "%d\n", pJ->id);
	fprintf(fp, "%d\n", pJ->ship->serialNumber);
	fprintf(fp, "%s\n", pJ->sourceHarborCode);
	fprintf(fp, "%s\n", pJ->destHarborCode);
	fprintf(fp, "%d##%d##%d\n", pJ->date.day, pJ->date.month, pJ->date.year);
	
	fprintf(fp, "%d\n", pJ->ticketsCount);
	for (int i = 0; i < pJ->ticketsCount; i++) {
		pTicket = pJ->tickets[i];

		if (!saveTicketToTxtFile(pTicket, fp, pJ->ship)) {
			printf("Error: Failed writing ticket to text file. Aborting...\n");
			return 0;
		}
	}

	return 1;
}

int saveTravelerToTxtFile(const Traveler* pP, FILE* fp) {
	if (!pP) return 0;

	fprintf(fp, "%d\n", pP->id);
	fprintf(fp, "%d\n", pP->age);
	fprintf(fp, "%s\n", (pP->name));

	int luggageCount = getLuggageCount(pP);
	fprintf(fp, "%d\n",luggageCount);

	Luggage* pLuggage = pP->luggageHead;

	while (pLuggage != NULL) {
		if (!saveLuggageToTxtFile(pLuggage, fp)) {
			printf("Error: Failed writing traveler luggage to text file. Aborting...\n");
			return 0;
		}
		pLuggage = pLuggage->next;
	}

	if (!saveMealToTxtFile(&pP->meal, fp)) {
		printf("Error: Failed wiriting meal to text file. Aborting...\n");
		return 0;
	}

	return 1;
}

int saveCrewMemberToTxtFile(const CrewMember* pCM, FILE* fp) {
	if (!pCM) return 0;

	fprintf(fp, "%s\n", pCM->name);
	fprintf(fp, "%d\n", pCM->id);
	fprintf(fp, "%s\n", pCM->role);
	fprintf(fp, "%d\n", pCM->age);
	return 1;
}

int saveTicketToTxtFile(const Ticket* pTicket, FILE* fp,const Ship* pShip) {
	if (!pTicket) return 0;

	fprintf(fp, "%d\n", pTicket->ticketNumber);
	fprintf(fp, "%d\n", pTicket->price);

	// Save identifier to avoid circular dependencies
	Traveler* pTraveler = pTicket->traveler;
	fprintf(fp, "%d\n", pTraveler ? pTraveler->id : -1);
	

	Cabin* pCabin = pTicket->cabin;

	fprintf(fp, "%d %d\n", pShip->serialNumber, pCabin != NULL ? pCabin->cabinNumber : -1);
	return 1;
}

int saveMealToTxtFile(const Meal* pMeal, FILE* fp) {
	if (!pMeal || !fp) return 0;

	fprintf(fp, "%d\n", pMeal->mealId);
	fprintf(fp, "%d\n", pMeal->mealType);
	fprintf(fp, "%.2lf\n", pMeal->price);
	fprintf(fp, "%d\n", pMeal->amount);
	fprintf(fp, "%s\n", pMeal->description);

	return 1;
}

int saveLuggageToTxtFile(const Luggage* pLuggage, FILE* fp) {
	if (!pLuggage) return 0;

	fprintf(fp, "%d\n", pLuggage->id);
	fprintf(fp, "%.2f\n", pLuggage->weight);


	return 1;
}