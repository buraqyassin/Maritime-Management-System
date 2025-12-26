#include "CrewMember.h"

int initCrewMember(CrewMember** ppCM) {
	char* s;
	*ppCM = (CrewMember*)calloc(1, sizeof(CrewMember));

	if (!(*ppCM)) {
		printf("Error: Failed to allocate memory for new crew member. Aborting...\n");
		return 0;
	}

	printf("Enter crew member name: ");
	if (!myGets((*ppCM)->name, NAME_LENGTH, stdin)) {
		printf("Error: Failed to get name from input. Aborting...\n");
		freeCrewMember(*ppCM);
		return 0;
	}

	if (!getIntFromUser(&(*ppCM)->id, "Enter crew member ID:")) {
		printf("Error: Failed to get ID from input. Aborting...\n");
		freeCrewMember(*ppCM);
		return 0;
	}

	printf("Enter crew member role: ");
	if (!myGets((*ppCM)->role, ROLE_LENGTH, stdin)) {
		printf("Error: Failed to get role from input. Aborting...\n");
		freeCrewMember(*ppCM);
		return 0;
	}

	if (!getIntFromUser(&(*ppCM)->age, "Enter crew member age:")) {
		printf("Error: Failed to get age from input. Aborting...\n");
		freeCrewMember(*ppCM);
		return 0;
	}

	return 1; 
}

int updateCrewMember(CrewMember* pCM) {
	printf("Enter new name (current: %s): ", pCM->name);
	myGets(pCM->name, NAME_LENGTH, stdin);

	printf("Enter new role (current: %s): ", pCM->role);
	myGets(pCM->role, ROLE_LENGTH, stdin);

	printf("Enter new age (current: %d): ", pCM->age);
	scanf(" %d", &pCM->age);
	getchar();

	return 1;
}

void freeCrewMember(CrewMember* pCM) {
	if (!pCM) return;
	free(pCM);
}

void printCrewMember(const CrewMember* pCM) {
	if (!pCM) return;

	printf(
		"CrewMember(id=%d, name='%s', age=%d, role='%s')\n",
		pCM->id,
		pCM->name,
		pCM->age,
		pCM->role
	);
}

void printCrewMemberV(const void* pCMPtr) {
	printCrewMember((CrewMember*)pCMPtr);
}
