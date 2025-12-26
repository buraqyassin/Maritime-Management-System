#ifndef __SHIP__
#define __SHIP__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Functions.h"
#include "Cabin.h"
#include "CrewMember.h"
#include "Traveler.h"
#include "Luggage.h"

#define SHIP_SERIAL_LENGTH 6
#define MIN_SERIAL_NUMBER 100000
#define MAX_SERIAL_NUMBER 999999
#define CABIN_NUMBER_PER_SHIP 100

typedef struct {
	int serialNumber;

	Cabin cabins[CABIN_NUMBER_PER_SHIP];
	int cabinsCount;

	Traveler* travelers;
	int travelersCount;

	int crewMembersCount;
	CrewMember* crewMembers;
} Ship;

int		initShip(Ship** ppShip);
void	freeShip(Ship* pShip);
void	freeShipV(void* pShip);

int		getShipSNFromUser(int* pSN);

int		addCabinToShip(Ship* pShip, const Cabin* pCabin);
int		addTravelerToShip(Ship* pShip, const Traveler* pTraveler);
int		addTravelerToShipTravelerArr(const Ship* pShip, const Traveler* pTraveler);
int		removeTravelerFromShip(Ship* pShip, const Traveler* pTraveler);

int		addCrewMemberToShip(Ship* pShip, const CrewMember* pCrewMember);
int		removeCrewMemberFromShip(Ship* pShip, const CrewMember* pCrewMember);
int		isCrewMemberAssignedToShip(const Ship* pShip, const CrewMember* pCM);
int     isLuggageOnShip(const Ship* pShip, const Luggage* pLuggage);

Cabin*	getCabinFromUser(const Ship* pShip);
int		getReservedCabinsCount(const Ship* pShip);

Cabin*	findNextAvailableCabin(const Ship* pShip);
Cabin*	findCabinByNumber(const Ship* pShip, int cabinNumber);
Traveler* findTravelerOnShip(const Ship* pShip, int travelerId);
int		compareShipsBySN(Ship* pShip1, Ship* pShip2);

void	printShip(const Ship* pShip);
void	printShipDetailsV(const void* val);
#endif //!__SHIP__