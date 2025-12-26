#ifndef __CREWMEMBER__
#define __CREWMEMBER__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Functions.h"

#define NAME_LENGTH 100
#define ROLE_LENGTH 50

typedef struct {
	char name[NAME_LENGTH];
	int id;
	char role[ROLE_LENGTH];
	int age;
} CrewMember;


int		initCrewMember(CrewMember** ppCM);
void	freeCrewMember(CrewMember* pCM);
int		updateCrewMember(CrewMember* pCM);


void	printCrewMember(const CrewMember* pCM);
void	printCrewMemberV(const void* pCMPtr);
#endif //!__CREWMEMBER__
