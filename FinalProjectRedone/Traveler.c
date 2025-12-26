#include "Traveler.h"
#include "Ticket.h"
#include "Luggage.h"

int initTraveler(Traveler** ppTraveler, Ticket* pTicket) {
	*ppTraveler = (Traveler*)calloc(1, sizeof(Traveler));

	if (!(*ppTraveler)) {
		printf("Error: Failed to allocate memory for traveler. Aborting...\n");
		return 0;
	}

	(*ppTraveler)->name = getStrExactName("Enter Traveler name: ");
	getIntFromUser(&(*ppTraveler)->id, "Enter traveler ID:");
	getIntFromUser(&(*ppTraveler)->age, "Enter traveler age:");

	(*ppTraveler)->ticket = pTicket;

	Meal* pMeal = &(*ppTraveler)->meal;
	if (!initMeal(pMeal)) {
		printf("Error: Failed to initialize traveler meal. Aborting...\n");
		freeTraveler(*ppTraveler);
		return 0;
	}

	return 1;
}

void freeTraveler(Traveler* pTraveler) {
	if (!pTraveler) return;

	free(pTraveler->name);

	Luggage* temp = pTraveler->luggageHead;
	Luggage* next;
	while (temp != NULL) {
		next = temp->next;
		freeLuggage(temp);
		temp = next;
	}

	free(pTraveler);
}

int addLuggage(Traveler* pTraveler, Luggage* pLuggage) {
	if (!pLuggage || !pTraveler) {
		return 0;
	}

	if (!pTraveler->luggageHead) {
		pTraveler->luggageHead = pLuggage;
		return 1;
	}

	Luggage* temp = pTraveler->luggageHead;
	while (temp->next != NULL) {
		temp = temp->next;
	}
	temp->next = pLuggage;
	pLuggage->prev = temp;


	return 1;
}

int removeLuggage(Traveler* pTraveler, const Luggage* pLuggage) {
	if (!pTraveler) return 0;
	if (!pLuggage) return 1;

	Luggage* temp = pTraveler->luggageHead;
	while (temp != NULL && temp->id != pLuggage->id) {
		temp = temp->next;
	}

	if (temp == NULL) return 1;

	luggageLinkedListDelete(&temp);

	temp->owner = NULL;
	return 1;
}

int getLuggageCount(const Traveler* pTraveler) {
	if (!pTraveler) return 0;
	int count = 0;

	Luggage* temp = pTraveler->luggageHead;

	while (temp != NULL) {
		count++;
		temp = temp->next;
	}
	return count;
}

void printTraveler(const Traveler* pTraveler) {
	if (!pTraveler) return;
	Ticket* pTicket = pTraveler->ticket;
	printf(
		"Traveler(id=%d, name='%s', age=%d, ticketNumber=%d, luggageCount=%d)\n",
		pTraveler->id,
		pTraveler->name,
		pTraveler->age,
		pTicket->ticketNumber,
		getLuggageCount(pTraveler)
	);
	
}

void printTravelerDetailsV(const void* travelerPtr) {
	if (!travelerPtr) return;

	const Traveler* pTraveler = (Traveler*)travelerPtr;
	printTraveler(pTraveler);

	printMeal(&pTraveler->meal);
	
	Luggage* pL = pTraveler->luggageHead;

	while (pL != NULL) {
		printLuggage(pL);
		pL = pL->next;
	}
}
