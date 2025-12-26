#ifndef __BIN_FILE_MNGR__
#define __BIN_FILE_MNGR__

#include <stdio.h>
#include <stdlib.h>
#include "Functions.h"
#include "FileFunctions.h"
#include "Harbor.h"
#include "HarborManager.h"
#include "MaritimeCompany.h"
#include "Ship.h"
#include "Traveler.h"
#include "Cabin.h"
#include "Meal.h"
#include "Luggage.h"
#include "Journey.h"
#include "Ticket.h"
#include "CrewMember.h"


int initHarborManagerFromBinFile(HarborManager** pManager, const char* fileName);
int initHarborFromBinFile(Harbor** pHarbor, FILE* fp);

int initMaritimeCompanyFromBinFile(MaritimeCompany** pComp, const char* fileName);
int initShipFromBinFile(Ship** pShip, FILE* fp);
int initCabinFromBinFile(Cabin** pCabin, FILE* fp, const Ship* pShip);
int initTravelerFromBinFile(Traveler** pTraveler, FILE* fp);
int initJourneyFromBinFile(Journey** pJourney, FILE* fp, const MaritimeCompany* pMC);
int initMealFromBinFile(Meal** pMeal, FILE* fp);
int initLuggageFromBinFile(Luggage** pLuggage, FILE* fp, const Traveler* pTraveler);
int initCrewMemberFromBinFile(CrewMember** pCrewMember, FILE* fp);
int initTicketFromBinFile(Ticket** pTicket, FILE* fp, const Journey* pJourney, const MaritimeCompany* pMC);

int saveHarborManagerToBinFile(HarborManager* pManager, const char* fileName);
int saveHarborToBinFile(Harbor* pHarbor, FILE* fp);

int saveMaritimeCompanyToBinFile(const MaritimeCompany* pComp, const char* fileName);
int saveShipToBinFile(Ship* pShip, FILE* fp);
int saveCabinToBinFile(Cabin* pCabin, FILE* fp);
int saveJourneyToBinFile(Journey* pJourney, FILE* fp);
int saveTravelerToBinFile(Traveler* pTraveler, FILE* fp);
int saveMealToBinFile(const Meal* pMeal, FILE* fp);
int saveLuggageToBinFile(const Luggage* pLuggage, FILE* fp);
int saveCrewMemberToBinFile(CrewMember* pCrewMember, FILE* fp);
int saveTicketToBinFile(Ticket* pTicket, FILE* fp, const Ship* pShip);


#endif // !__BIN_FILE_MNGR__
