#ifndef __MARITIME_COMPANY__
#define __MARITIME_COMPANY__

#include <stdio.h>
#include <stdlib.h>
#include "Functions.h"
#include "Ship.h"
#include "Journey.h"


typedef enum { eNone, eSourceCode, eDestCode, eDate, eNofSortOpt } eSortOption;
static const char* sortOptStr[eNofSortOpt];

typedef struct {
	char* name;
	Ship* ships;
	int shipsCount;

	Journey** journies;
	int journiesCount;
	eSortOption	journeySortType;
} MaritimeCompany;

int			initMaritimeCompany(MaritimeCompany** ppMC);
void		freeMaritimeCompany(MaritimeCompany* pMC);

int			addShipToCompany(MaritimeCompany* pMC, const Ship* pShip);
int			removeShipFromCompany(MaritimeCompany* pMC, const Ship* pShip);

int			addJourneyToCompany(MaritimeCompany* pMC, const Journey* pJourney);
int			removeJourneyFromCompany(MaritimeCompany* pMC, const Journey* pJourney);

int			isCrewMemberPartOfCompany(const MaritimeCompany* pMC, const CrewMember* pCM);
int			removeCrewMemberFromCompany(const MaritimeCompany* pMC, const CrewMember* pCM);

int			getShipIndex(const MaritimeCompany* pMC, const Ship* pShip);
int			getJourneyIndex(const MaritimeCompany* pMC, const Journey* pJourney);
eSortOption getSortTypeFromUser();

Traveler*	findTravelerInCompanyById(MaritimeCompany* pMC,int travelerId);
CrewMember* findCrewMemberInCompanyById(MaritimeCompany* pMC, int crewMemberId);
Ship*		findShipBySerialNumber(const MaritimeCompany* pMC, int sn);
Journey*	findJourney(const MaritimeCompany* pMaritimeCompany);
int			sortCompanyJournies(MaritimeCompany** pMaritimeCompany);

void		printMaritimeCompany(const MaritimeCompany* pMC);
void		printMaritimeCompanyDetails(const MaritimeCompany* pMC);
#endif //!__MARITIME_COMPANY__