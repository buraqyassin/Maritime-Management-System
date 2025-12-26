#include "Luggage.h"

int initLuggage(Luggage** ppLuggage, const Traveler* pTraveler) {
    *ppLuggage = (Luggage*)calloc(1, sizeof(Luggage));
    if (!*ppLuggage) return 0;

    (*ppLuggage)->owner = pTraveler;

    getIntFromUser(&(*ppLuggage)->id, "Enter luggage id:");
    getDoubleFromUser(&(*ppLuggage)->weight, "Enter luggage weight:");
    return 1;
}

void freeLuggage(Luggage* pLuggage) {
    if (!pLuggage) return;

    free(pLuggage);
}
int luggageLinkedListDelete(Luggage** pLuggage) {
    if (!(*pLuggage)) return 0;

    Luggage* prev = (*pLuggage)->prev;
    Luggage* next = (*pLuggage)->next;

    prev->next = (*pLuggage)->next;
    next->prev = (*pLuggage)->prev;
}

Luggage* findLuggageById(Traveler* pTraveler, int id) {
    if (!pTraveler) return NULL;

    Luggage* temp = pTraveler->luggageHead;

    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }

        temp = temp->next;
    }

    printf("Error: Could not find luggage with id '%d'.\n",id);
    return NULL;
}

double calculateTotalLuggageWeight(const Luggage* pLuggage) {
    if (!pLuggage) return 0.0;

    double totalWeight = pLuggage->weight;

    Luggage* temp = pLuggage->prev;
    while (temp != NULL) {
        totalWeight += temp->weight;
        temp = temp->prev;
    }

    temp = pLuggage->next;
    while (temp != NULL) {
        totalWeight += temp->weight;
        temp = temp->next;
    }

    return totalWeight;
}

void printLuggage(const Luggage* pLuggage) {
    if (!pLuggage) return;

    printf(
        "Luggage(id=%d, weight=%.2f)\n",
        pLuggage->id,
        pLuggage->weight
    );
}

void printLuggageV(const void* pLuggagePtr) {
    if (!pLuggagePtr) return;

    const Luggage* pLuggage = (Luggage*)pLuggagePtr;
    printLuggage(pLuggage);
}