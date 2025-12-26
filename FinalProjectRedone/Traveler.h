#ifndef __TRAVELER__
#define __TRAVELER__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Functions.h"
#include "Ticket.h"
#include "Meal.h"

struct Luggage;

typedef struct {
	int id;
	int age;
	char* name;

	struct Luggage* luggageHead;
	struct Ticket* ticket;
	Meal meal;
} Traveler;

int		initTraveler(Traveler** ppTraveler, Ticket* pTicket);
void	freeTraveler(Traveler* pTraveler);

int     addLuggage(Traveler* pTraveler, struct Luggage* pLuggage);
int     removeLuggage(Traveler* pTraveler, struct Luggage* pLuggage);
int		getLuggageCount(const Traveler* pTraveler);

void	printTraveler(const Traveler* pTraveler);
void	printTravelerDetailsV(const void* travelerPtr);

#endif //!__TRAVELER__