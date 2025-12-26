#include "BinaryFileManager.h"

int initHarborManagerFromBinFile(HarborManager** ppManager, const char* fileName) {
	*ppManager = (HarborManager*)calloc(1, sizeof(HarborManager));

	if (!(*ppManager)) {
		printf("Error: Failed to allocate memory for harbor manager. Aborting...\n");
		return 0;
	}

	FILE* fp = fopen(fileName, "rb");

	if (!fp) {
		printf("Error: Failed to open harbor manager file '%s'. Aborting...\n", fileName);
		FREE_STRUCT_AND_RETURN_0(HarborManager, *ppManager);
	}

	if (!L_init(&(*ppManager)->harbors)) {
		printf("Error: Failed to initialize harbors list. Aborting...\n");
		freeHarborManager(*ppManager);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	int harborsCount;
	if (!readIntFromFile(&harborsCount, fp, "Error: Failed to read harbors count. Aborting...\n")) {
		freeHarborManager(*ppManager);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	Harbor* pHarbor = NULL;

	for (int i = 0; i < harborsCount; i++) {
		if (!initHarborFromBinFile(&pHarbor, fp)) {
			printf("Error: Failed to load harbor from binary file. Aborting...\n");
			freeHarborManager(*ppManager);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		addHarbor(*ppManager, pHarbor);
	}

	fclose(fp);
	return 1;
}

int initHarborFromBinFile(Harbor** pHarbor, FILE* fp) {
	*pHarbor = (Harbor*)calloc(1, sizeof(Harbor));
	if (!(*pHarbor)) return 0;

	(*pHarbor)->name = readStringFromFile(fp, "Error: Failed reading harbor name from binary file.\n");
	if (!(*pHarbor)->name) FREE_STRUCT_AND_RETURN_0(Harbor, *pHarbor);

	(*pHarbor)->country = readStringFromFile(fp, "Error: Failed reading harbor country from binary file.\n");
	if (!(*pHarbor)->country) FREE_STRUCT_AND_RETURN_0(Harbor, *pHarbor);

	(*pHarbor)->coordinate = readStringFromFile(fp, "Error: Failed reading harbor coordinate from binary file.\n");
	if (!(*pHarbor)->coordinate) FREE_STRUCT_AND_RETURN_0(Harbor, *pHarbor);

	if (!readCharsFromFile((*pHarbor)->code, HARBOR_CODE_LENGTH +1, fp, "Error: Failed reading harbor code from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Harbor, *pHarbor);

	return 1;
}

int initMaritimeCompanyFromBinFile(MaritimeCompany** ppComp, const char* fileName) {
	Ship* pShip = NULL;
	Journey* pJourney = NULL;
	int sortTypeNum;
	*ppComp = (MaritimeCompany*)calloc(1, sizeof(MaritimeCompany));

	if (!(*ppComp)) {
		printf("Error: Failed to allocate memory for maritime company. Aborting...\n");
		freeMaritimeCompany(*ppComp);
		return 0;
	}

	FILE* fp = fopen(fileName, "rb");

	if (!fp) {
		printf("Error: Failed to open file '%s' for reading. Aborting...\n", fileName);
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	(*ppComp)->name = readStringFromFile(fp, "Error: Failed reading company name from binary file. Aborting...\n");
	if (!(*ppComp)->name) {
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	if (!readIntFromFile(&(*ppComp)->shipsCount, fp, "Error: Failed reading ships count from binary file. Aborting...\n")) {
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	(*ppComp)->ships = (Ship*)calloc((*ppComp)->shipsCount, sizeof(Ship));
	if (!(*ppComp)->ships) {
		printf("Error: Failed to allocate memory for ships. Aborting...\n");
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}
	
	for (int i = 0; i < (*ppComp)->shipsCount; i++) {
		if (!initShipFromBinFile(&pShip, fp)) {
			printf("Error: Failed reading ship from binary file. Aborting...\n");
			freeMaritimeCompany(*ppComp);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		(*ppComp)->ships[i] = *pShip;
	}

	if (!readIntFromFile(&(*ppComp)->journiesCount, fp, "Error: Failed reading journies count from binary file. Aborting...\n")) {
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	(*ppComp)->journies = (Journey**)calloc((*ppComp)->journiesCount, sizeof(Journey*));
	if (!(*ppComp)->journies) {
		printf("Error: Failed allocating memory for journies. Aborting...\n"); 
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	
	for (int i = 0; i < (*ppComp)->journiesCount; i++) {
		if (!initJourneyFromBinFile(&pJourney, fp,*ppComp)) {
			printf("Error: Failed reading journey from binary file. Aborting...\n");
			freeMaritimeCompany(*ppComp);
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		(*ppComp)->journies[i] = pJourney;
	}

	if (!readIntFromFile(&sortTypeNum, fp, "Error: Failed reading journey sort type from binary file. Aborting...\n")) {
		freeMaritimeCompany(*ppComp);
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	(*ppComp)->journeySortType = (eSortOption)sortTypeNum;

	fclose(fp);
	return 1;
}

int initShipFromBinFile(Ship** pShip, FILE* fp) {
	Traveler* pTraveler = NULL;
	CrewMember* pCM = NULL;
	Cabin* pCabin = NULL;

	*pShip = (Ship*)calloc(1, sizeof(Ship));
	if (!(*pShip)) return 0;

	if (!readIntFromFile(&(*pShip)->serialNumber, fp, "Error: Failed reading ship serial number from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ship,*pShip);

	if (!readIntFromFile(&(*pShip)->travelersCount, fp, "Error: Failed reading ship travelers count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ship, *pShip);

	if ((*pShip)->travelersCount > 0) {
		(*pShip)->travelers = (Traveler*)calloc((*pShip)->travelersCount, sizeof(Traveler));
		if (!(*pShip)->travelers) {
			printf("Error: Failed to allocate memory for travelers. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
		}

		for (int i = 0; i < (*pShip)->travelersCount; i++) {
			if (!initTravelerFromBinFile(&pTraveler, fp)) {
				printf("Error: Failed to load traveler from binary file. Aborting...\n");
				FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
			}
			(*pShip)->travelers[i] = *pTraveler;
		}
	}
	
	if (!readIntFromFile(&(*pShip)->cabinsCount, fp, "Error: Failed reading ship cabins count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ship, *pShip);

	for (int i = 0; i < (*pShip)->cabinsCount; i++) {
		if (!initCabinFromBinFile(&pCabin, fp, *pShip)) {
			printf("Error: Failed to load cabin from binary file. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
		}

		(*pShip)->cabins[i] = *pCabin;
	}

	if (!readIntFromFile(&(*pShip)->crewMembersCount, fp, "Error: Failed reading ship crew members count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ship, *pShip);

	if ((*pShip)->crewMembersCount > 0) {
		(*pShip)->crewMembers = (CrewMember*)calloc((*pShip)->crewMembersCount, sizeof(CrewMember));
		if (!(*pShip)->crewMembers) {
			printf("Error: Failed to allocate memory for crew members. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
		}

		for (int i = 0; i < (*pShip)->crewMembersCount; i++) {
			if (!initCrewMemberFromBinFile(&pCM, fp)) {
				printf("Error: Failed to load traveler from binary file. Aborting...\n");
				FREE_STRUCT_AND_RETURN_0(Ship, *pShip);
			}
			(*pShip)->crewMembers[i] = *pCM;
		}
	}

	return 1;
}

int initCabinFromBinFile(Cabin** pCabin, FILE* fp, const Ship* pShip) {
	Traveler* pTraveler = NULL;
	Luggage* pLuggage = NULL;
	int id;
	int luggageCount = 0;

	*pCabin = (Cabin*)calloc(1, sizeof(Cabin));
	if (!(*pCabin)) return 0;

	if (!readIntFromFile(&(*pCabin)->cabinNumber, fp, "Error: Failed reading cabin number from binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);
	if (!readIntFromFile(&(*pCabin)->isReserved, fp, "Error: Failed reading cabin reservation status from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);
	if (!readIntFromFile(&(*pCabin)->luggageCount, fp, "Error: Failed reading luggage count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);

	if ((*pCabin)->luggageCount > 0) {
		(*pCabin)->luggage = (Luggage**)calloc((*pCabin)->luggageCount, sizeof(Luggage*));
		if (!(*pCabin)->luggage)
			FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);
	}

	if (!readIntFromFile(&(*pCabin)->travelersCount, fp, "Error: Failed reading cabin travelers count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);
	
	// Expect to read traveler ids, look them up in the company and then assign them
	// Also, since luggage was loaded during initTraveler - read it from the traveler struct
	for (int i = 0; i < (*pCabin)->travelersCount; i++) {
		if (!readIntFromFile(&id, fp, "Error: Failed reading traveler id from binary file.\n"))
			FREE_STRUCT_AND_RETURN_0(Cabin, *pCabin);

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

int initTravelerFromBinFile(Traveler** pTraveler, FILE* fp) {
	Luggage* pLuggage = NULL;
	Luggage* prev = NULL;
	int luggageCount;
	
	*pTraveler = (Traveler*)calloc(1, sizeof(Traveler));
	if (!(*pTraveler)) return 0;

	if (!readIntFromFile(&(*pTraveler)->id, fp, "Error: Failed reading traveler id form binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);
	if (!readIntFromFile(&(*pTraveler)->age, fp, "Error: Failed reading traveler age form binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);

	(*pTraveler)->name = readStringFromFile(fp, "Error: Failed reading traveler name from binary file.\n");
	if (!(*pTraveler)->name) FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);

	if (!readIntFromFile(&luggageCount, fp, "Error: Failed reading traveler luggage count form binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);

	for (int i = 0; i < luggageCount; i++) {
		if (!initLuggageFromBinFile(&pLuggage, fp, *pTraveler)) {
			printf("Error: Failed reading luggage from binary file...\n");
			FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);
		}
		pLuggage->prev = prev;

		if (prev) {
			prev->next = pLuggage;
		}
		else {
			(*pTraveler)->luggageHead = pLuggage;
		}
		prev = pLuggage;
	}

	Meal* pMeal = &(*pTraveler)->meal;
	if (!initMealFromBinFile(&pMeal, fp)) FREE_STRUCT_AND_RETURN_0(Traveler, *pTraveler);

	return 1;
}

int initJourneyFromBinFile(Journey** pJourney, FILE* fp, const MaritimeCompany* pMC) {
	Ship* pShip = NULL;
	Ticket* pTicket = NULL;
	int sn;

	*pJourney = (Journey*)calloc(1, sizeof(Journey));
	if (!(*pJourney)) return 0;

	if (!readIntFromFile(&(*pJourney)->id, fp, "Error: Failed reading journey id from binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
	if (!readIntFromFile(&sn, fp, "Error: Failed reading journey ship sn from binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);

	pShip = findShipBySerialNumber(pMC, sn);
	if (!pShip) FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
	(*pJourney)->ship = pShip;

	if (!readCharsFromFile((*pJourney)->sourceHarborCode, HARBOR_CODE_LENGTH +1, fp, "Error: Failed reading journey source harbor code from binary file.\n")) 
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
	if (!readCharsFromFile((*pJourney)->destHarborCode, HARBOR_CODE_LENGTH + 1, fp, "Error: Failed reading journey destination harbor code from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);

	if (!loadDateFromFile(&(*pJourney)->date, fp))
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);

	if (!readIntFromFile(&(*pJourney)->ticketsCount, fp, "Error: Failed reading journey tickets count from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);

	if ((*pJourney)->ticketsCount > 0) {
		(*pJourney)->tickets = (Ticket**)calloc((*pJourney)->ticketsCount, sizeof(Ticket*));
		if (!(*pJourney)->tickets) {
			printf("Error: Failed to allocate memory for tickets. Aborting...\n");
			FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
		}

		for (int i = 0; i < (*pJourney)->ticketsCount; i++) {
			if (!initTicketFromBinFile(&pTicket, fp, *pJourney, pMC)) {
				printf("Error: Failed to read journey ticket from binary file.\n");
				FREE_STRUCT_AND_RETURN_0(Journey, *pJourney);
			}

			(*pJourney)->tickets[i] = pTicket;
		}
	}

	return 1;
}

int initTicketFromBinFile(Ticket** pTicket, FILE* fp, const Journey* pJourney, const MaritimeCompany* pMC) {
	int id, shipSn;
	Traveler* pTraveler = NULL;
	Cabin* pCabin = NULL;

	*pTicket = (Ticket*)calloc(1, sizeof(Ticket));
	if (!(*pTicket)) return 0;
	(*pTicket)->journey = pJourney;

	if (!readIntFromFile(&(*pTicket)->ticketNumber, fp, "Error: Failed reading ticket number from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);
	if (!readIntFromFile(&(*pTicket)->price, fp, "Error: Failed reading ticket price from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

	if (!readIntFromFile(&id, fp, "Error: Failed reading ticket traveler id from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

	// If there is no traveler connected to the ticket - skip
	if (id != -1) {
		pTraveler = findTravelerInCompanyById(pMC, id);

		if (!pTraveler) FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

		(*pTicket)->traveler = pTraveler;
		pTraveler->ticket = *pTicket;
		pCabin = (*pTicket)->cabin;
	}

	if (!readIntFromFile(&shipSn, fp, "Error: Failed reading ticket ship sn from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);
	if (!readIntFromFile(&id, fp, "Error: Failed reading ticket cabin id from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Ticket, *pTicket);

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

int initCrewMemberFromBinFile(CrewMember** pCrewMember, FILE* fp) {
	*pCrewMember = (CrewMember*)calloc(1, sizeof(CrewMember));
	if (!(*pCrewMember)) return 0;

	if (!readCharsFromFile((*pCrewMember)->name, sizeof((*pCrewMember)->name), fp, "Error: Failed reading crew member name from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(CrewMember, *pCrewMember);
	if (!readIntFromFile(&(*pCrewMember)->id, fp, "Error: Failed reading crew member id from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(CrewMember, *pCrewMember);
	if (!readCharsFromFile((*pCrewMember)->role, sizeof((*pCrewMember)->role), fp, "Error: Failed reading crew member role from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(CrewMember, *pCrewMember);
	if (!readIntFromFile(&(*pCrewMember)->age, fp, "Error: Failed reading crew member age from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(CrewMember, *pCrewMember);
	return 1;
}

int initMealFromBinFile(Meal** pMeal, FILE* fp) {
	if (!(*pMeal) || !fp) return 0;
	int mealTypeNum, descriptionLength;

	if (!readIntFromFile(&(*pMeal)->mealId, fp, "Error: Failed reading meal id from binary file.\n")) return 0;

	fread(&mealTypeNum, sizeof(MealType), 1, fp);
	(*pMeal)->mealType = (MealType)mealTypeNum;

	if (!readDoubleFromFile(&(*pMeal)->price, fp, "Error: Failed reading meal type from binary file.\n")) return 0;
	if (!readIntFromFile(&(*pMeal)->amount, fp, "Error: Failed reading amount from binary file.\n")) return 0;
	if (!readIntFromFile(&descriptionLength, fp, "Error: Failed reading meal description from binary file.\n")) return 0;
	if (!readCharsFromFile(&(*pMeal)->description, descriptionLength, fp, "Error: Failed reading meal description from binary file.\n")) return 0;

	return 1;
}

int initLuggageFromBinFile(Luggage** pLuggage, FILE* fp, const Traveler* pTraveler) {
	*pLuggage = (Luggage*)calloc(1, sizeof(Luggage));
	if (!(*pLuggage)) return 0;

	if (!readIntFromFile(&(*pLuggage)->id, fp, "Error: Failed reading luggage id from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Luggage, *pLuggage);
	if (!readDoubleFromFile(&(*pLuggage)->weight, fp, "Error: Failed reading luggage weight from binary file.\n"))
		FREE_STRUCT_AND_RETURN_0(Luggage, *pLuggage);

	(*pLuggage)->owner = pTraveler;

	return 1;
}

// -------------------------------------------------------------------------------------
int saveHarborManagerToBinFile(HarborManager* pManager, const char* fileName) {
	if (!pManager) return 0;

	FILE* fp = fopen(fileName, "wb");
	if (!fp) {
		printf("Error: Failed to open file '%s' for writing. Aborting...\n", fileName);
		return 0;
	}

	int harborCount = getNumberOfHarbors(pManager);
	if (!writeIntToFile(harborCount, fp, "Error: Failed writing harbor count to binary file. Aborting...\n")) {
		fclose(fp);
		return 0;
	}

	NODE* pNode = pManager->harbors.head.next;

	while (pNode != NULL) {
		if (!saveHarborToBinFile(pNode->key, fp)) {
			printf("Error: Failed writing harbor to binary file. Aborting...\n");
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}

		pNode = pNode->next;
	}

	fclose(fp);
	return 1;
}

int saveMaritimeCompanyToBinFile(const MaritimeCompany* pComp, const char* fileName) {
	if (!pComp) return 0;

	FILE* fp = fopen(fileName, "wb");
	if (!fp) {
		printf("Error: Failed opening file '%s' for writing. Aborting...\n", fileName);
		return 0;
	}

	if (!writeStringToFile(pComp->name, fp, "Error: Failed writing company name to binary file. Aborting...\n")) {
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	if (!writeIntToFile(pComp->shipsCount, fp, "Error: Failed writing ships count to binary file. Aborting...\n")) {
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	for (int i = 0; i < pComp->shipsCount; i++) {
		if (!saveShipToBinFile(&pComp->ships[i], fp)) {
			printf("Error: Failed writing ship to binary file. Aborting...\n");
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}
	}

	if (!writeIntToFile(pComp->journiesCount, fp, "Error: Failed writing journies count to binary file. Aborting...\n")) {
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	for (int i = 0; i < pComp->journiesCount; i++) {
		if (!saveJourneyToBinFile(pComp->journies[i], fp)) {
			printf("Error: Failed writing journey to binary file. Aborting...\n");
			CLOSE_THE_FILE_AND_RETURN_0(fp);
		}
	}

	if (!writeIntToFile(pComp->journeySortType, fp, "Error: Failed writing journey sort type to binary file. Aborting...\n")) {
		CLOSE_THE_FILE_AND_RETURN_0(fp);
	}

	fclose(fp);
	return 1;
}

int saveJourneyToBinFile(Journey* pJourney, FILE* fp) {
	if (!pJourney) return 0;

	Ticket* pTicket = NULL;

	if (!writeIntToFile(pJourney->id, fp, "Error: Failed wiritng journey id to binary file. Aborting...\n"))
		return 0;
	if (!writeIntToFile(pJourney->ship->serialNumber, fp, "Error: Failed wiritng journey ship serial number to binary file. Aborting...\n"))
		return 0;
	if (!writeCharsToFile(pJourney->sourceHarborCode, HARBOR_CODE_LENGTH +1, fp, "Error: Failed writing journey source harbor code to binary file. Aborting...\n"))
		return 0;
	if (!writeCharsToFile(pJourney->destHarborCode, HARBOR_CODE_LENGTH +1, fp, "Error: Failed writing journey destination harbor code to binary file. Aborting...\n"))
		return 0;

	if (!saveDateToFile(&pJourney->date, fp)) return 0;

	if (!writeIntToFile(pJourney->ticketsCount, fp, "Error: Failed wiritng journey tickets count to binary file. Aborting...\n")) return 0;
	for (int i = 0; i < pJourney->ticketsCount; i++) {
		pTicket = pJourney->tickets[i];

		if (!saveTicketToBinFile(pTicket, fp, pJourney->ship)) {
			printf("Error: Failed writing ticket to binary file. Aborting...\n");
			return 0;
		}
	}

	return 1;
}

int saveShipToBinFile(Ship* pShip, FILE* fp) {
	if (!pShip) return 0;

	if (!writeIntToFile(pShip->serialNumber, fp, "Error: Failed writing ship serial number to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pShip->travelersCount, fp, "Error: Failed writing ship travelers count to binary file. Aborting...\n"))
		return 0;

	for (int i = 0; i < pShip->travelersCount; i++) {
		if (!saveTravelerToBinFile(&pShip->travelers[i], fp)) {
			printf("Error: Failed writing traveler to binary file. Aborting...\n");
			return 0;
		}
	}

	if (!writeIntToFile(pShip->cabinsCount, fp, "Error: Failed writing ship cabins count to binary file. Aborting...\n"))
		return 0;

	for (int i = 0; i < pShip->cabinsCount; i++) {
		if (!saveCabinToBinFile(&pShip->cabins[i], fp)) {
			printf("Error: Failed writing cabin to binary file. Aborting...\n");
			return 0;
		}
	}

	if (!writeIntToFile(pShip->crewMembersCount, fp, "Error: Failed writing ship crew members count to binary file. Aborting...\n"))
		return 0;

	for (int i = 0; i < pShip->crewMembersCount; i++) {
		if (!saveCrewMemberToBinFile(&pShip->crewMembers[i], fp)) {
			printf("Error: Failed writing crew member to binary file. Aborting...\n");
			return 0;
		}
	}

	return 1;
}

int saveHarborToBinFile(Harbor* pHarbor, FILE* fp) {
	if (!pHarbor) return 0;

	if (!writeStringToFile(pHarbor->name, fp, "Error: Failed writing harbor name to binary file. Aborting...\n"))
		return 0;

	if (!writeStringToFile(pHarbor->country, fp, "Error: Failed writing harbor country to binary file. Aborting...\n"))
		return 0;

	if (!writeStringToFile(pHarbor->coordinate, fp, "Error: Failed writing harbor coordinate to binary file. Aborting...\n"))
		return 0;

	if (!writeCharsToFile(pHarbor->code, HARBOR_CODE_LENGTH + 1, fp, "Error: Failed writing harbor code to binary file. Aborting...\n"))
		return 0;

	return 1;
}

int saveCabinToBinFile(Cabin* pCabin, FILE* fp) {
	if (!pCabin) return 0;

	if (!writeIntToFile(pCabin->cabinNumber, fp, "Error: Failed writing cabin number to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pCabin->isReserved, fp, "Error: Failed writing cabin reservation status to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pCabin->luggageCount, fp, "Error: Failed writing cabin luggage count to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pCabin->travelersCount, fp, "Error: Failed writing cabin travelers count to binary file. Aborting...\n"))
		return 0;

	for (int i = 0; i < pCabin->travelersCount; i++) {
		if (!writeIntToFile(pCabin->travelers[i]->id,fp,"Error: Failed writing cabin traveler id to binary file. Aborting...\n"))
			return 0;
	}

	return 1;
}

int saveTravelerToBinFile(Traveler* pTraveler, FILE* fp) {
	if (!pTraveler) return 0;

	if (!writeIntToFile(pTraveler->id, fp, "Error: Failed writing traveler id to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pTraveler->age, fp, "Error: Failed writing traveler age to binary file. Aborting...\n"))
		return 0;

	if (!writeStringToFile(pTraveler->name, fp, "Error: Failed writing traveler name to binary file. Aborting...\n"))
		return 0;

	int luggageCount = getLuggageCount(pTraveler);
	if (!writeIntToFile(luggageCount, fp, "Error: Failed writing traveler luggage count to binary file. Aborting...\n"))
		return 0;
	
	Luggage* pLuggage = pTraveler->luggageHead;

	while (pLuggage != NULL) {
		if (!saveLuggageToBinFile(pLuggage, fp)) {
			printf("Error: Failed writing traveler luggage to binary file. Aborting...\n");
			return 0;
		}
		pLuggage = pLuggage->next;
	}

	if (!saveMealToBinFile(&pTraveler->meal, fp)) {
		printf("Error: Failed wiriting meal to binary file. Aborting...\n");
		return 0;
	}

	return 1;
}

int saveMealToBinFile(const Meal* pMeal, FILE* fp) {
	if (!pMeal || !fp) return 0;

	if (!writeIntToFile(pMeal->mealId, fp, "Error: Failed writing meal id to binary file. Aborting...\n"))
		return 0;
	if (!writeIntToFile(pMeal->mealType, fp, "Error: Failed writing meal type to binary file. Aborting...\n"))
		return 0;
	if (!writeDoubleToFile(pMeal->price, fp, "Error: Failed writing meal price to binary file. Aborting...\n"))
		return 0;
	if (!writeIntToFile(pMeal->amount, fp, "Error: Failed writing meal amount to binary file. Aborting...\n"))
		return 0;
	if (!writeStringToFile(pMeal->description, fp, "Error: Failed writing meal description to binary file. Aborting...\n"))
		return 0;

	return 1;
}

int saveLuggageToBinFile(const Luggage* pLuggage, FILE* fp) {
	if (!pLuggage) return 0;

	if (!writeIntToFile(pLuggage->id, fp, "Error: Failed writing luggage id to binary file. Aborting...\n"))
		return 0;
	if (!writeDoubleToFile(pLuggage->weight, fp, "Error: Failed writing luggage weight to binary file. Aborting...\n"))
		return 0;

	return 1;
}

int saveTicketToBinFile(Ticket* pTicket, FILE* fp, const Ship* pShip) {
	if (!pTicket) return 0;

	if (!writeIntToFile(pTicket->ticketNumber, fp, "Error: Failed writing ticket number to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pTicket->price, fp, "Error: Failed writing ticket price to binary file. Aborting...\n"))
		return 0;

	// Save identifier to avoid circular dependencies
	Traveler* pTraveler = pTicket->traveler;
	if (!writeIntToFile(pTraveler ? pTraveler->id : -1, fp, "Error: Failed writing ticket traveler id to binary file. Aborting...\n"))
		return 0;
	

	Cabin* pCabin = pTicket->cabin;

	if (!writeIntToFile(pShip->serialNumber, fp, "Error: Failed writing ticket ship id to binary file. Aborting...\n"))
		return 0;

	if (!writeIntToFile(pCabin ? pCabin->cabinNumber : -1, fp, "Error: Failed writing ticket cabin number to binary file. Aborting...\n"))
		return 0;

	return 1;
}

int saveCrewMemberToBinFile(CrewMember* pCrewMember, FILE* fp) {
	if (!pCrewMember) return 0;

	if (!writeCharsToFile(pCrewMember->name, sizeof(pCrewMember->name), fp, "Error: Failed writing crew member name to binary file. Aborting...\n")) return 0;
	if (!writeIntToFile(pCrewMember->id, fp, "Error: Failed writing crew member id to binary file. Aborting...\n")) return 0;
	if (!writeCharsToFile(pCrewMember->role, sizeof(pCrewMember->role), fp, "Error: Failed writing crew member role to binary file. Aborting...\n")) return 0;
	if (!writeIntToFile(pCrewMember->age, fp, "Error: Failed writing crew member age to binary file. Aborting...\n")) return 0;

	return 1;
}
