#ifndef __TXT_FILE_MNGR__
#define __TXT_FILE_MNGR__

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

int initHarborManagerFromTxtFile(HarborManager** pManager, const char* fileName);
int initHarborFromTxtFile(Harbor** pHarbor, FILE* fp);

int	initMaritimeCompanyFromTxtFile(MaritimeCompany** pComp, const char* fileName);
int initShipFromTxtFile(Ship** pShip, FILE* fp);
int initCabinFromTxtFile(Cabin** pCabin, FILE* fp, Ship* pShip);
int initTravelerFromTxtFile(Traveler** pTraveler, FILE* fp);
int initJourneyFromTxtFile(Journey** pJourney, FILE* fp, const MaritimeCompany* pMC);
int initMealFromTxtFile(Meal** pMeal, FILE* fp);
int initLuggageFromTxtFile(Luggage** pLuggage, FILE* fp, const Traveler* pTraveler);
int initCrewMemberFromTxtFile(CrewMember** pCM, FILE* fp);
int initTicketFromTxtFile(Ticket** pTicket, FILE* fp,const Journey* pJourney, const MaritimeCompany* pMC);

int	saveHarborManagerToTxtFile(HarborManager* pManager, const char* fileName);
int saveHarborToTxtFile(Harbor* pHarbor, FILE* fp);

int	saveMaritimeCompanyToTxtFile(const MaritimeCompany* pComp, const char* fileName);
int saveShipToTxtFile(const Ship* pS, FILE* fp);
int saveCabinToTxtFile(const Cabin* pR, FILE* fp);
int saveJourneyToTxtFile(const Journey* pJ, FILE* fp);
int saveTravelerToTxtFile(const Traveler* pP, FILE* fp);
int saveMealToTxtFile(const Meal* pMeal, FILE* fp);
int saveLuggageToTxtFile(const Luggage* pLuggage, FILE* fp);
int saveCrewMemberToTxtFile(const CrewMember* pCM, FILE* fp);
int saveTicketToTxtFile(const Ticket* pTicket, FILE* fp, const Ship* pShip);

#endif //!__TXT_FILE_MNGR__