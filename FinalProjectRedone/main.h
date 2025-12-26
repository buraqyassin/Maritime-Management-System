#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "Harbor.h"
#include "HarborManager.h"
#include "MaritimeCompany.h"
#include "Cabin.h"
#include "CrewMember.h"
#include "Journey.h"
#include "Luggage.h"
#include "Meal.h"
#include "Ship.h"
#include "Ticket.h"
#include "Traveler.h"
#include "BinaryFileManager.h"
#include "TextFileManager.h"

#define SHIP_COMPANY_FILE_NAME "company"
#define SHIP_COMPANY_TXT_FILE_NAME SHIP_COMPANY_FILE_NAME ".txt"
#define SHIP_COMPANY_BIN_FILE_NAME SHIP_COMPANY_FILE_NAME ".bin"

#define HARBOR_MANAGER_FILE_NAME "harbor_manager"
#define HARBOR_MANAGER_TXT_FILE_NAME HARBOR_MANAGER_FILE_NAME ".txt"
#define HARBOR_MANAGER_BIN_FILE_NAME HARBOR_MANAGER_FILE_NAME ".bin"

#define FROM_BIN_FILE 1
#define FROM_TXT_FILE 2
#define FROM_USER 3


typedef enum {
	eLoadSystem,				// Load system from text / binary files, or none.
	eSaveSystem,				// Save system into files
	eAddNewStruct,				// Adds new struct (ship, cabin, etc.) to its place.
	ePrintSystem,				// Print all the system objects.
	ePrintSpecificStruct,		// Print Specific component by identifier.
	eSortJournies,				// Sort journies.
	eSearchJourney,				// Search for a specifc journey.

	eRemoveTravelerFromJourney,	// Removes a traveler from it's journey and update related structs.
	eCalculateTravelerLuggage,	// Calculate the total weight of the traveler's luggage.
	eUpdateCrewMember,			// Updates a crew member's role in the ship
	eExitProgram,				// Exit program option
	eNoOption					// Placeholder for enum size
} eMenuOption;

const char* menuStrings[eNoOption] = {
	"Load system from file",
	"Save system to file",
	"Add new struct",
	"Print system",
	"Print specific struct",
	"Sort Journies",
	"Find Journey",
	"Remove traveler from journey",
	"Calculate traveler's luggage weight",
	"Update crew member's details",
	"Exit"
};

typedef enum {
	eHarbor,
	eShip,
	eCabin,
	eCrewMember,
	eJourney,
	eTicket,
	eTraveler,
	eMeal,
	eLuggage,
	eNoStruct
} StructEnum;

const char* structNames[eNoStruct] = {
	"Harbor",
	"Ship",
	"Cabin",
	"Crew member",
	"Journey",
	"Ticket",
	"Traveler",
	"Meal",
	"Traveler Luggage"
};

eMenuOption getMenuOption();
StructEnum	getStructFromUser();
Ship*		getShipFromUser(MaritimeCompany* pCompany);

int			initializeSystemFromBinFile(HarborManager** pManager, MaritimeCompany** pCompany);
int			initializeSystemFromTxtFile(HarborManager** pManager, MaritimeCompany** pCompany);
int			initializeSystemManually(HarborManager** pManager, MaritimeCompany** pCompany);

int			saveSystemToBinFile(const HarborManager* pManager, const MaritimeCompany* pCompany);
int			saveSystemToTxtFile(const HarborManager* pManager, const MaritimeCompany* pCompany);

int			loadSystem(HarborManager** pManager, MaritimeCompany** pCompany);
int			saveSystem(HarborManager** pManager, MaritimeCompany** pCompany);
int			addNewStruct(HarborManager* pManager, MaritimeCompany* pCompany);
void		printWholeSystem(const HarborManager* pManager, const MaritimeCompany* pCompany);
void		printComponent(const HarborManager* pManager, const MaritimeCompany* pCompany);

