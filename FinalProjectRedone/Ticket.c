#include "Ticket.h"
#include "Traveler.h"
#include "Cabin.h"
#include "Journey.h"

int initTicket(Ticket** ppTicket, const Journey* pJourney) {
	*ppTicket = (Ticket*)calloc(1, sizeof(Ticket));

	if (!(*ppTicket)) {
		printf("Error: Failed to allocate memory for new ticket. Aborting...\n");
		return 0;
	}

	if (!getIntFromUser(&(*ppTicket)->ticketNumber, "Enter ticket number:")) {
		freeTicket(*ppTicket);
		return 0;
	};

	if (!getIntFromUser(&(*ppTicket)->price, "Enter price number:")) {
		freeTicket(*ppTicket);
		return 0;
	};

	if (!addTicketToJourney(pJourney, *ppTicket)) {
		printf("Error: Failed to assign ticket to journey. Aborting...\n");
		freeTicket(*ppTicket);
		return 0;
	}

	(*ppTicket)->journey = pJourney;

	return 1;
}

void freeTicket(Ticket* pTicket) {
	if (!pTicket) return;
	free(pTicket);
}

void assignTravelerToTicket(Ticket* pTicket, Traveler* traveler) {
	if (!pTicket) return;
	pTicket->traveler = traveler;
}

void assignCabinToTicket(Ticket* pTicket, Cabin* cabin) {
	if (!pTicket) return;
	pTicket->cabin = cabin;
}

int isTicketAssignedToTraveler(const Ticket* pTicket) {
	if (!pTicket) return 0;
	return pTicket->traveler != NULL;
}

int isTicketAssignedToJourney(const Ticket* pTicket) {
	if (!pTicket) return 0;
	return pTicket->journey != NULL;
}

int isTicketAssignedToCabin(const Ticket* pTicket) {
	if (!pTicket) return 0;
	return pTicket->cabin != NULL;
}

int isSameTicket(const Ticket* t1, const Ticket* t2) {
	if (!t1 || !t2) return 0;

	return t1->ticketNumber == t2->ticketNumber;
}

void removeTravelerFromTicket(Ticket* pTicket) {
	if (!pTicket) return;
	pTicket->traveler = NULL;
}

void removeJourneyFromTicket(Ticket* pTicket) {
	if (!pTicket) return;
	pTicket->journey = NULL;
}

void removeCabinFromTicket(Ticket* pTicket) {
	if (!pTicket) return;
	pTicket->cabin = NULL;
}

void printTicket(const Ticket* pTicket) {
	if (!pTicket) return;
	Traveler* pTraveler = pTicket->traveler;
	Journey* pJourney = pTicket->journey;
	Cabin* pCabin = pTicket->cabin;

	printf(
		"Ticket(number=%d, price=%d, travelerId=%d, shipSn=%d, cabinNumber=%d)\n",
		pTicket->ticketNumber,
		pTicket->price,
		pTraveler ? pTraveler->id : -1,
		pJourney->ship->serialNumber,
		pCabin ? pCabin->cabinNumber : -1
	);
}

void printTicketV(const void* pTicketPtr) {
	if (!pTicketPtr) return;
	const Ticket* pTicket = (Ticket*)pTicketPtr;
	printTicket(pTicket);
}
