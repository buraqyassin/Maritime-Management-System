#include "Harbor.h"

int initHarbor(Harbor** ppHarbor) {
	*ppHarbor = (Harbor*)calloc(1, sizeof(Harbor));

	if (!(*ppHarbor)) {
		printf("Error: Failed to allocate memory for new harbor. Aborting...\n");
		return 0;
	}

	getHarborCode((*ppHarbor)->code);
	(*ppHarbor)->name = getStrExactName("Enter Harbor Name: ");
	(*ppHarbor)->country = getStrExactName("Enter Harbor Country: ");
	(*ppHarbor)->coordinate = getStrExactName("Enter Harbor Coordinate: ");

	if (!(*ppHarbor)->name || !(*ppHarbor)->country || !(*ppHarbor)->coordinate) {
		printf("Failed to get harbor details. Aborting...\n");
		freeHarbor(*ppHarbor);
		return 0;
	}

	return 1;
}

void freeHarbor(Harbor* pHarbor) {
	if (!pHarbor) return;

	free(pHarbor->name);
	free(pHarbor->country);
	free(pHarbor->coordinate);
	free(pHarbor);
}

void freeHarborV(const void* val) {
	const Harbor* pHarbor = (const Harbor*)val;
	freeHarbor(pHarbor);
}

void getHarborCode(char* code) {
	char* temp;
	int ok;

	do {
		printf("Enter harbor code, %d upper-case characters:", HARBOR_CODE_LENGTH);
		temp = getStrExactName("");

		ok = strlen(temp) == HARBOR_CODE_LENGTH;

		if (!ok) {
			printf("Error: harbor code should be %d characters long. Try again...\n", HARBOR_CODE_LENGTH);
			continue;
		}

		for (int i = 0; i < HARBOR_CODE_LENGTH; i++) {
			if (isupper(temp[i]) == 0) {
				printf("Error: harbor code should be all upper-case characters. Try again...\n");
				ok = !ok;
				break;
			}
		}
	} while (!ok);

	strcpy(code, temp);
}

int compareHarborsByCode(const Harbor* p1, const Harbor* p2) {
	if (!p1 || !p2) return 0;

	return strcmp(p1->code, p2->code);
}

void printHarbor(const Harbor* pHarbor) {
	printf(
		"Harbor(Code='%s', Name='%s', Country='%s', Coords='%s')\n",
		pHarbor->code,
		pHarbor->name,
		pHarbor->country,
		pHarbor->coordinate
	);
}

void printHarborV(const void* val) {
	const Harbor* pHarbor = (const Harbor*)val;
	printHarbor(pHarbor);
}