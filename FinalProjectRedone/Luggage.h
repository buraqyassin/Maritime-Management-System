#ifndef __LUGGAGE__
#define __LUGGAGE__

#include <stdio.h>
#include <stdlib.h>
#include "Functions.h"
#include "Traveler.h"

typedef struct {
    int id;
    double weight;

    Traveler* owner;

    // Double-linked list members
    struct Luggage* next;
    struct Luggage* prev;
} Luggage;

int         initLuggage(Luggage** ppLuggage,const Traveler* pTraveler);
void        freeLuggage(Luggage* pLuggage);

int         luggageLinkedListDelete(Luggage** pLuggage);
Luggage*    findLuggageById(Traveler* pTraveler, int id);

double      calculateTotalLuggageWeight(const Luggage* pLuggage);

void        printLuggage(const Luggage* pLuggage);
void        printLuggageV(const void* pLuggagePtr);

#endif //!__LUGGAGE__