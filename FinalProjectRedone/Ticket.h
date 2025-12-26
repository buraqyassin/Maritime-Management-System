#ifndef __TICKET__
#define __TICKET__

#include <stdio.h>
#include <stdlib.h>

struct Traveler;
struct Cabin;
struct Journey;

typedef struct {
	int ticketNumber;
	int price;
	struct Traveler* traveler;
	struct Journey* journey;
	struct Cabin* cabin;
	
} Ticket;

int		initTicket(Ticket** ppTicket, const struct Journey* pJourney);
void	freeTicket(Ticket* pTicket);

void	assignTravelerToTicket(Ticket* pTicket, struct Traveler* traveler);
void	assignCabinToTicket(Ticket* pTicket, struct Cabin* cabin);

int		isTicketAssignedToTraveler(const Ticket* pTicket);
int		isTicketAssignedToJourney(const Ticket* pTicket);
int		isTicketAssignedToCabin(const Ticket* pTicket);
int		isSameTicket(const Ticket* t1, const Ticket* t2);

void	removeTravelerFromTicket(Ticket* pTicket);
void	removeJourneyFromTicket(Ticket* pTicket);
void	removeCabinFromTicket(Ticket* pTicket);

void	printTicket(const Ticket* pTicket);
void	printTicketV(const void* pTicketPtr);

#endif //!__TICKET__