#include "Journey.h"
#include "Ticket.h"

int initJourney(Journey** ppJourney, const Ship* pShip, const Harbor* srcHarbor, const Harbor* dstHarbor) {
	*ppJourney = (Journey*)calloc(1, sizeof(Journey));

	if (!(*ppJourney)) {
		printf("Error: Failed to allocate memory for new journey. Aborting...\n");
		return 0;
	}

	getIntFromUser(&(*ppJourney)->id, "Enter journey id: ");

	if (compareHarborsByCode(srcHarbor, dstHarbor) == 0) {
		printf("Error: Source and destination harbors are the same. Aborting...\n");
		freeJourney(*ppJourney);
		return 0;
	}

	strcpy((*ppJourney)->sourceHarborCode, srcHarbor->code);
	strcpy((*ppJourney)->destHarborCode, dstHarbor->code);
	(*ppJourney)->ship = pShip;
	getCorrectDate(&(*ppJourney)->date);

	return 1;
}

void freeJourney(Journey* pJourney) {
	if (!pJourney) return;

	if (pJourney->tickets) {
		for (int i = 0; i < pJourney->ticketsCount; i++) {
			freeTicket(&pJourney->tickets[i]);
		}
		free(pJourney->tickets);
	}

	free(pJourney);
}

void freeJourneyV(void* pJourneyPtr) {
	Journey* temp = (Journey*)pJourneyPtr;
	freeJourney(temp);
}

int removeTicketFromJourney(Journey* pJourney, const Ticket* pTicket) {
	if (!pJourney) return 0;
	if (!pTicket) return 1;

	int index;
	for (index = pJourney->ticketsCount; index >= 0; index--) {
		Ticket* temp = pJourney->tickets[index];
		if (temp->ticketNumber == pTicket->ticketNumber) {
			break;
		}
	}

	if (index == -1) {
		return 1;
	}

	pJourney->tickets[index] = pJourney->tickets[pJourney->ticketsCount - 1];

	Ticket** newTicketsArr = (Ticket**)realloc(pJourney->tickets, (pJourney->ticketsCount - 1) * sizeof(Ticket*));

	if ((pJourney->ticketsCount - 1) && !newTicketsArr) {
		printf("Error: Failed to shrink tickets array. Aborting...\n");
		pJourney->tickets[index] = pTicket;
		return 0;
	}

	pJourney->tickets = newTicketsArr;
	pJourney->ticketsCount--;

	return 1;
}

int addTicketToJourney(Journey* pJourney, Ticket* pTicket) {
	if (!pJourney || !pTicket) {
		return 0;
	}

	Ticket** newTicketsArr = (Ticket**)realloc(pJourney->tickets, (pJourney->ticketsCount + 1) * sizeof(Ticket*));

	if (!newTicketsArr) {
		printf("Error: Failed to allocate memory for the ticket. Aborting...\n");
		return 0;
	}

	pJourney->tickets = newTicketsArr;
	pJourney->tickets[pJourney->ticketsCount] = pTicket;
	pJourney->ticketsCount++;

	return 1;
}

int removeTravelerFromJourney(Journey* pJourney, const Traveler* pTraveler) {
	if (!pJourney || !pTraveler) return 0;

	Ticket* pTricket = pTraveler->ticket;
	
	removeTravelerFromShip(pJourney->ship, pTraveler);
	removeTravelerFromTicket(pTricket);
	removeCabinFromTicket(pTricket);
}

// Compares two journeys by date
int compareJourneyByDate(const void* Journey1, const void* Journey2) {
	const Journey* pJourney1 = *(const Journey**)Journey1;
	const Journey* pJourney2 = *(const Journey**)Journey2;
	return compareDate(&pJourney1->date, &pJourney2->date);
}

// Compares two journeys by source harbor code
int compareJourneyBySourceHarborCode(const void* Journey1, const void* Journey2) {
	const Journey* pJourney1 = *(const Journey**)Journey1;
	const Journey* pJourney2 = *(const Journey**)Journey2;
	return strcmp(pJourney1->sourceHarborCode, pJourney2->sourceHarborCode);
}

// Compares two journeys by destination harbor code
int compareJourneyByDestHarborCode(const void* Journey1, const void* Journey2) {
	const Journey* pJourney1 = *(const Journey**)Journey1;
	const Journey* pJourney2 = *(const Journey**)Journey2;
	return strcmp(pJourney1->destHarborCode, pJourney2->destHarborCode);
}

Ticket* findNextAvailableTicket(Journey* pJourney) {
	if (!pJourney) return NULL;

	Ticket* pTicket;

	for (int i = 0; i < pJourney->ticketsCount; i++) {
		pTicket = pJourney->tickets[i];
		if (!pTicket->traveler) {
			return pTicket;
		}
	}

	return NULL;
}

Ticket* findTicketByNumber(Journey* pJourney, int ticketNumber) {
	if (!pJourney) return NULL;
	Ticket* temp = NULL;

	for (int i = 0; i < pJourney->ticketsCount; i++) {
		temp = pJourney->tickets[i];
		if (temp->ticketNumber == ticketNumber) {
			return temp;
		}
	}

	printf("Error: Could not find ticket with number '%d'.\n", ticketNumber);
	return NULL;
}

void printJourney(const Journey* pJourney) {
	if (!pJourney) return;

	printf(
		"Journey(ship=%d, source='%s',destination='%s', date='%d/%d/%d')\n",
		pJourney->ship->serialNumber,
		pJourney->sourceHarborCode,
		pJourney->destHarborCode,
		pJourney->date.day, pJourney->date.month, pJourney->date.year
	);
}

void printJourneyDetailsV(void* pJourneyPtr) {
	if (!pJourneyPtr) return;

	printf("\n");
	const Journey* temp = *(Journey**)pJourneyPtr;
	printJourney(temp);

	for (int i = 0; i < temp->ticketsCount; i++) {
		printTicket(temp->tickets[i]);
	}

	printf("\n");
}
