#include "HarborManager.h"

int initHarborManager(HarborManager** ppManager) {

	*ppManager = (HarborManager*)calloc(1, sizeof(HarborManager));

	if (!(*ppManager)) {
		printf("Error: Failed to allocate memory for harbor manager. Aborting...\n");
		return 0;
	}

	if (!L_init(&(*ppManager)->harbors)) {
		printf("Error: Failed to initialize harbors list. Aborting...\n");
		freeHarborManager(*ppManager);
		return 0;
	}

	return 1;
}

void freeHarborManager(HarborManager* pManager) {
	if (!pManager) return;

	L_free(&pManager->harbors, freeHarborV);

	free(pManager);
}

int addHarbor(HarborManager* pManager, Harbor* pHarbor) {
	if (!pHarbor)
		return 0;

	int comp;
	Harbor* pTemp;
	NODE* pPrevNode = &pManager->harbors.head;
	NODE* pNode = pPrevNode->next;

	while (pNode != NULL) {
		pTemp = (Harbor*)pNode->key;

		comp = compareHarborsByCode(pHarbor, pTemp);
		if (comp == 0) {
			printf("Error: Harbor already exists in harbors list. Aborting...\n");
			return 0;
		}
		else if (comp < 0) {
			return L_insert(pPrevNode, pHarbor) != NULL;
		}
		pPrevNode = pNode;
		pNode = pNode->next;
	}

	return L_insert(pPrevNode, pHarbor) != NULL;
}

int removeHarbor(HarborManager* pManager, Harbor* pHarbor) {
	if (!pHarbor)
		return 0;

	int comp;
	Harbor* pTemp;
	NODE* pPrevNode = &pManager->harbors.head;
	NODE* pNode = pPrevNode->next;

	while (pNode != NULL) {
		pTemp = (Harbor*)pNode->key;

		if (compareHarborsByCode(pHarbor, pTemp) == 0) {
			return L_delete(pPrevNode, freeHarborV);
		}
		pPrevNode = pNode;
		pNode = pNode->next;
	}

	return 1;
}

Harbor* findHarborByCode(const HarborManager* pManager, const char* code) {
	NODE* pNode = pManager->harbors.head.next;

	if (!pNode)
		return NULL;

	Harbor* pTemp;
	int comp;
	while (pNode != NULL) {
		pTemp = (Harbor*)pNode->key;

		comp = strcmp(pTemp->code, code);
		if (comp == 0)
			return pTemp;

		// Return Null if current harbor's code is "bigger" than the code we're looking for
		if (comp > 0)
			return NULL;

		pNode = pNode->next;
	}

	return NULL;
}

Harbor* getHarborFromUser(const HarborManager* pManager) {
	char code[HARBOR_CODE_LENGTH + 1];
	Harbor* harbor;

	getHarborCode(code);
	harbor = findHarborByCode(pManager, code);
	if (!harbor) {
		printf("Error: Couldn't find harbor with code: '%s', Try again...\n", code);
		return NULL;
	}
		
	return harbor;
}

int	getNumberOfHarbors(const HarborManager* pManager) {
	int num = 0;
	NODE* pN = pManager->harbors.head.next;

	while (pN != NULL) {
		num++;
		pN = pN->next;
	}

	return num;
}

void printHarborManager(const HarborManager* pManager) {
	printf(
		"HarborManager(harborsCount=%d)\n",
		getNumberOfHarbors(pManager)
	);
}

void printHarborManagerDetails(const HarborManager* pManager) {
	printHarborManager(pManager);
	L_print(&pManager->harbors, printHarborV);
	printf("\n");
}
