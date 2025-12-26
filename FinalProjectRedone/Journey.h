#ifndef __JOURNEY__
#define __JOURNEY__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Date.h"
#include "Functions.h"
#include "Traveler.h"
#include "Ship.h"
#include "Harbor.h"
#include "HarborManager.h"

struct Ticket;

typedef struct {
	int id;
	Ship* ship;

	char sourceHarborCode[HARBOR_CODE_LENGTH + 1];
	char destHarborCode[HARBOR_CODE_LENGTH + 1];
	Date date;

	struct Ticket** tickets;
	int ticketsCount;
} Journey;

int			initJourney(Journey** ppJourney, const Ship* pShip, const Harbor* srcHarbor, const Harbor* dstHarbor);
void		freeJourney(Journey* pJourney);
void		freeJourneyV(void* pJourneyPtr);

int			addTicketToJourney(Journey* pJourney, struct Ticket* pTicket);
int			removeTicketFromJourney(Journey* pJourney, const Ticket* pTicket);
int			removeTravelerFromJourney(Journey* journey, const Traveler* pTraveler);

int			compareJourneyByDate(const void* Journey1, const void* Journey2);
int			compareJourneyBySourceHarborCode(const void* Journey1, const void* Journey2);
int			compareJourneyByDestHarborCode(const void* Journey1, const void* Journey2);

Ticket*		findNextAvailableTicket(Journey* pJourney);
Ticket*		findTicketByNumber(Journey* pJourney, int ticketNumber);

void		printJourney(const Journey* pJourney);
void		printJourneyDetailsV(void* pJourneyPtr);

#endif //!__JOURNEY__