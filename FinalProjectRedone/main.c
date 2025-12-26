#include "main.h"

eMenuOption getMenuOption() {
	int option;

	for (int i = 0; i < eNoOption; i++)
		printf("%d)\t%s\n", i+1, menuStrings[i]);
	printf("Enter option: (1-%d): ", eNoOption);
	scanf(" %d", &option);
	getchar();

	return (eMenuOption)(option-1);
}

StructEnum getStructFromUser() {
	int ok, option;

	printf("Select struct:\n");
	for (int i = 0; i < eNoStruct; i++) {
		printf("%d) %s\n", i + 1, structNames[i]);
	}

	do {
		printf("Enter struct number (1-%d): ", eNoStruct);
		scanf(" %d", &option);
		getchar();
		
		ok = option > 0 && option <= eNoStruct;

		if (!ok) printf("Error: Invalid option. Try again...\n");
	} while (!ok);

	return (StructEnum)(option - 1);
}

int initializeSystemManually(HarborManager** pManager, MaritimeCompany** pCompany) {
	if (!initHarborManager(pManager)) return 0;

	if (!initMaritimeCompany(pCompany)) {
		freeHarborManager(pManager);
		return 0;
	}

	return 1;
}

int initializeSystemFromBinFile(HarborManager** pManager, MaritimeCompany** pCompany) {
	if (*pManager) {
		freeHarborManager(*pManager);
	}

	if (*pCompany) {
		freeMaritimeCompany(*pCompany);
	}

	if (!initHarborManagerFromBinFile(pManager, HARBOR_MANAGER_BIN_FILE_NAME)) {
		printf("Error: Failed loading harbor manager from binary file. Aborting...\n");
		return 0;
	}

	if (!initMaritimeCompanyFromBinFile(pCompany, SHIP_COMPANY_BIN_FILE_NAME)) {
		printf("Error: Failed loading maritime company from binary file. Aborting...\n");
		freeHarborManager(pManager);
		return 0;
	}

	return 1;
}

int initializeSystemFromTxtFile(HarborManager** pManager, MaritimeCompany** pCompany) {
	if (*pManager) {
		freeHarborManager(*pManager);
	}

	if (*pCompany) {
		freeMaritimeCompany(*pCompany);
	}

	if (!initHarborManagerFromTxtFile(pManager, HARBOR_MANAGER_TXT_FILE_NAME)) {
		printf("Error: Failed loading harbor manager from text file. Aborting...\n");
		return 0;
	}

	if (!initMaritimeCompanyFromTxtFile( pCompany, SHIP_COMPANY_TXT_FILE_NAME)) {
		printf("Error: Failed loading maritime company from text file. Aborting...\n");
		freeHarborManager(pManager);
		return 0;
	}

	return 1;
}

int loadSystem(HarborManager** pManager, MaritimeCompany** pCompany) {
	int option, ok;
	do {
		printf("Select where to load the system from:\n");
		printf("%d) Binary files\n", FROM_BIN_FILE);
		printf("%d) Text files\n", FROM_TXT_FILE);
		printf("Enter number (%d-%d): ", FROM_BIN_FILE, FROM_TXT_FILE);
		scanf("%d", &option);
		getchar();

		ok = option >= FROM_BIN_FILE && option <= FROM_TXT_FILE;

		if (!ok)
			printf("Error: Invalid input. Try again...\n");

	} while (!ok);
	
	switch (option) {
		case FROM_BIN_FILE:
			ok = initializeSystemFromBinFile(pManager, pCompany);
			break;
		case FROM_TXT_FILE:
			ok = initializeSystemFromTxtFile(pManager, pCompany);
			break;
	}
	printf("Loaded system successfully!\n");
	return ok;
}

int saveSystem(HarborManager** pManager, MaritimeCompany** pCompany) {
	int option, ok;
	do {
		printf("Select where to save the system to:\n");
		printf("%d) Binary files\n", FROM_BIN_FILE);
		printf("%d) Text files\n", FROM_TXT_FILE);
		printf("Enter number (%d-%d): ", FROM_BIN_FILE, FROM_TXT_FILE);

		scanf("%d", &option);
		getchar();

		ok = option >= FROM_BIN_FILE && option <= FROM_TXT_FILE;

		if (!ok)
			printf("Error: Invalid input. Try again...\n");

	} while (!ok);

	switch (option) {
	case FROM_BIN_FILE:
		ok = saveSystemToBinFile(pManager, pCompany);
		break;
	case FROM_TXT_FILE:
		ok = saveSystemToTxtFile(pManager, pCompany);
		break;
	}

	return ok;
}

int addNewStruct(HarborManager* pManager, MaritimeCompany* pCompany) {
	StructEnum selectStruct = getStructFromUser();
	int option,ok = 0;
	Ship* pShip = NULL;
	Cabin* pCabin = NULL;
	CrewMember* pCM = NULL;
	Harbor* srcHarbor = NULL;
	Harbor* dstHarbor = NULL;
	Traveler* pTraveler = NULL;
	Luggage* pLuggage = NULL;
	Journey* pJourney = NULL;
	Ticket* pTicket = NULL;
	Meal pMeal = { 0 };


	switch (selectStruct) {
	case eCabin:
		printf("Adding cabin:\n");

		
		pShip = getShipFromUser(pCompany);
		if (!pShip) break;

		printf("Ship found!\n");
		if (!initCabin(&pCabin)) break;

		if (!addCabinToShip(pShip, pCabin)) {
			freeCabin(pCabin);
			break;
		}

		ok = 1;
		break;
	case eCrewMember:
		printf("Adding crew member:\n");
		
		Ship* pShip = getShipFromUser(pCompany);
		if (!pShip) break;

		if (initCrewMember(&pCM))
			if (!addCrewMemberToShip(pShip, pCM)) {
				freeCrewMember(pCM);
			}

		ok = 1;
		break;
	case eHarbor:
		printf("Adding harbor:\n");

		if (!initHarbor(&srcHarbor)) break;
		
		if (!addHarbor(pManager, srcHarbor)) {
			freeHarbor(srcHarbor);
		}

		ok = 1;
		break;
	case eJourney:
		printf("Adding journey:\n");

		pShip = getShipFromUser(pCompany);
		if (!pShip) break;

		Harbor* srcHarbor = getHarborFromUser(pManager);
		if (!srcHarbor) break;
		Harbor* dstHarbor = getHarborFromUser(pManager);
		if (!dstHarbor) break;
				
		if (!initJourney(&pJourney, pShip, srcHarbor, dstHarbor)) break;
		if (!addJourneyToCompany(pCompany, pJourney)) {
			freeJourney(pJourney);
		}

		ok = 1;
		break;
	case eLuggage:
		printf("Adding luggage:\n");
		
		getIntFromUser(&option, "Enter traveler id: ");

		pTraveler = findTravelerInCompanyById(pCompany, option);
		if (!pTraveler) break;

		if (!initLuggage(&pLuggage, pTraveler)) break;

		if (!addLuggage(pTraveler, pLuggage)) {
			printf("Error: Failed adding luggage to traveler. Aborting...\n");
			freeLuggage(pLuggage);
		}

		pTicket = pTraveler->ticket;
		pCabin = pTicket->cabin;
		if (!addLuggageToCabin(pCabin, pLuggage)) {
			printf("Error: Failed adding luggage to cabin. Aborting...\n");
			removeLuggage(pTraveler, pLuggage);
			freeLuggage(pLuggage);
			break;
		}

		ok = 1;
		break;
	case eMeal:
		printf("Adding meal:\n");

		getIntFromUser(&option, "Enter traveler id: ");
		pTraveler = findTravelerInCompanyById(pCompany, option);
		if (!pTraveler) break;

		if (!initMeal(&pMeal)) break;
				
		pTraveler->meal = pMeal;

		ok = 1;
		break;
	case eShip:
		printf("Adding ship:\n");

		if (!initShip(&pShip)) break;

		if (!addShipToCompany(pCompany, pShip)) {
			freeShip(pShip);
		}

		ok = 1;
		break;
	case eTicket:
		printf("Adding ticket:\n");
		
		pJourney = findJourney(pCompany);
		if (!pJourney) break;

		if (!initTicket(&pTicket, pJourney)) break;

		ok = 1;
		break;
	case eTraveler:
		printf("Adding traveler:\n");

		pJourney = findJourney(pCompany);
		if (!pJourney) break;

		pTicket = findNextAvailableTicket(pJourney);
		if (!pTicket) {
			printf("Error: There are no available tickets for this journey.\n");
			break;
		}		
		
		if (initTraveler(&pTraveler,pTicket)) {
			assignTravelerToTicket(pTicket, pTraveler);

			printf("Adding traveler to ship...\n");
			if (!addTravelerToShip(pJourney->ship, pTraveler)) {
				freeTraveler(pTraveler);
				removeTravelerFromTicket(pTicket);
			}
		}

		ok = 1;
		break;
	default:
		break;
	}

	if(ok)
		printf("%s was added successfully!\n", structNames[selectStruct]);
}

void printWholeSystem(const HarborManager* pManager, const MaritimeCompany* pCompany) {
	printHarborManagerDetails(pManager);

	printMaritimeCompanyDetails(pCompany);
}

void printComponent(const HarborManager* pManager,const MaritimeCompany* pCompany) {
	StructEnum selectedStruct = getStructFromUser();
	int option;
	char* stringId = NULL;

	Ship* pShip = NULL;
	Cabin* pCabin = NULL;
	CrewMember* pCM = NULL;
	Harbor* pHarbor = NULL;
	Traveler* pTraveler = NULL;
	Luggage* pLuggage = NULL;
	Journey* pJourney = NULL;
	Ticket* pTicket = NULL;

	switch (selectedStruct) {
		case eCabin:
			getShipSNFromUser(&option);
			pShip = findShipBySerialNumber(pCompany, option);

			if (!pShip) break;

			getIntFromUser(&option, "Enter cabin number:");
			pCabin = findCabinByNumber(pShip, option);

			if (!pCabin) {
				printf("Error: Could not find cabin number %d\n", option);
				break;
			}

			printCabin(pCabin);
			break;
		case eCrewMember:
			getIntFromUser(&option, "Enter crew member ID:");
			pCM = findCrewMemberInCompanyById(pCompany, option);

			if (!pCM) break;

			printCrewMember(pCM);
			break;
		case eHarbor:
			stringId = getStrExactName("Enter harbor code: ");
			pHarbor = findHarborByCode(pManager, stringId);
			
			if (!pHarbor) {
				printf("Error: Could not find harbor with code '%s'\n", stringId);
				break;
			}

			printHarbor(pHarbor);
			break;
		case eJourney:
			pJourney = findJourney(pCompany);
			if (!pJourney) break;

			printJourney(pJourney);
			break;
		case eLuggage:
			getIntFromUser(&option, "Enter traveler ID:");

			pTraveler = findTravelerInCompanyById(pCompany, option);

			if (!pTraveler) break;

			getIntFromUser(&option, "Enter luggage ID: ");
			pLuggage = findLuggageById(pTraveler, option);

			if (!pLuggage) break;

			printLuggage(pLuggage);

			break;
		case eMeal:
			getIntFromUser(&option, "Enter traveler ID:");

			pTraveler = findTravelerInCompanyById(pCompany, option);
			if (!pTraveler) break;

			printMeal(&pTraveler->meal);

			break;
		case eShip:
			getShipSNFromUser(&option);

			pShip = findShipBySerialNumber(pCompany, option);

			if (!pShip) break;

			printShip(pShip);
			break;
		case eTicket:
			pJourney = findJourney(pCompany);
			if (!pJourney) break;

			getIntFromUser(&option, "Enter ticket number:");
			pTicket = findTicketByNumber(pJourney, option);

			if (!pTicket) break;

			printTicketV(pTicket);
			break;
		case eTraveler:
			getIntFromUser(&option, "Enter traveler ID:");

			pTraveler = findTravelerInCompanyById(pCompany, option);

			if (!pTraveler) break;

			printTraveler(pTraveler);
			break;
	}

	if (stringId) free(stringId);
}

Ship* getShipFromUser(MaritimeCompany* pCompany) {
	int sn;
	printf("Select ship to add to:\n");
	getIntFromUser(&sn, "Enter ship serial number:");

	Ship* pShip = findShipBySerialNumber(pCompany, sn);

	if (!pShip) return NULL;

	return pShip;
}

int saveSystemToBinFile(const HarborManager* pManager, const  MaritimeCompany* pCompany) {
	if (!saveHarborManagerToBinFile(pManager, HARBOR_MANAGER_BIN_FILE_NAME)) {
		printf("Error: Failed saving harbor manager to binary file. Aborting...\n");
		return 0;
	}

	if (!saveMaritimeCompanyToBinFile(pCompany, SHIP_COMPANY_BIN_FILE_NAME)) {
		printf("Error: Failed saving maritime company to binary file. Aborting...\n");
		freeHarborManager(pManager);
		return 0;
	}

	return 1;
}

int saveSystemToTxtFile(HarborManager* pManager, MaritimeCompany* pCompany) {
	if (!saveHarborManagerToTxtFile(pManager, HARBOR_MANAGER_TXT_FILE_NAME)) {
		printf("Error: Failed saving harbor manager to text file. Aborting...\n");
		return 0;
	}

	if (!saveMaritimeCompanyToTxtFile(pCompany, SHIP_COMPANY_TXT_FILE_NAME)) {
		printf("Error: Failed saving maritime company to text file. Aborting...\n");
		return 0;
	}

	return 1;
}

int main() {
	int shouldExit = 0;
	int genericInt = 0;
	double genericDouble = 0.0;
	eMenuOption selectedOption;
	MaritimeCompany* pCompany = NULL;
	HarborManager* pManager = NULL;
	StructEnum selectedStruct;

	Journey* pJourney = NULL;
	Traveler* pTraveler = NULL;
	Ticket* pTicket;


	if (!initializeSystemManually(&pManager, &pCompany)) {
		printf("Error: Failed to initialize harbor manager and maritime company. Exiting...\n");
		return -1;
	}

	do {
		selectedOption = getMenuOption();

		switch (selectedOption) {
			case eLoadSystem:
				printf("---Initialize System---\n");
				loadSystem(&pManager, &pCompany);
				break;

			case eSaveSystem:
				printf("---Save System---\n");
				saveSystem(pManager, pCompany);
				break;

			case eAddNewStruct:
				printf("-----Add New Struct----\n");

				addNewStruct(pManager, pCompany);
				break;
			case ePrintSystem:
				printf("---Print Whole System--\n");

				printWholeSystem(pManager, pCompany);
				break;
			case ePrintSpecificStruct:
				printf("----Print Component----\n");

				printComponent(pManager, pCompany);
				break;
			case eSortJournies:
				printf("-----Sort Journies-----\n");
				sortCompanyJournies(&pCompany);

				break;
			case eSearchJourney:
				printf("-----Find Journey------\n");
				
				pJourney = findJourney(pCompany);
				if (!pJourney) break;

				printJourney(pJourney);
				pJourney = NULL;
				break;
			case eRemoveTravelerFromJourney:
				printf("----Remove Traveler----\n");
				getIntFromUser(&genericInt, "Enter traveler ID:");
				pTraveler = findTravelerInCompanyById(pCompany,genericInt);

				if (!pTraveler) break;
				
				pTicket = pTraveler->ticket;
				if (!pTicket) {
					printf("Error: Unexpected state where a traveler doesn't have a ticket. Aborting...\n");
					break;
				}

				removeTravelerFromJourney(pTicket->journey, pTraveler);

				break;
			case eCalculateTravelerLuggage:
				printf("----Calculate Weight---\n");

				getIntFromUser(&genericInt, "Enter traveler ID:");
				pTraveler = findTravelerInCompanyById(pCompany, genericInt);
				if (!pTraveler) break;

				genericDouble = calculateTotalLuggageWeight(pTraveler->luggageHead);

				printf("The total luggage weight for traveler with id '%d' is: %.2f\n", genericInt, genericDouble);
				break;
			case eUpdateCrewMember:
				printf("--Update Crew Member---\n");

				getIntFromUser(&genericInt, "Enter crew member ID: ");
				CrewMember* pCM = findCrewMemberInCompanyById(pCompany, genericInt);

				if (!pCM) break;

				updateCrewMember(pCM);

				break;
			case eExitProgram:
				shouldExit = 1;
				break;
		default:
			printf("Error: Invalid option. Try again...\n");
			break;
		}

		printf("===============================\n");
	} while (shouldExit == 0);
}