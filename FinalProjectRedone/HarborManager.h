#ifndef __HARBOR_MANAGER__
#define __HARBOR_MANAGER__

#include "GeneralList.h"
#include "Harbor.h"

typedef struct {
	LIST harbors;
} HarborManager;

int		initHarborManager(HarborManager** ppManager);
void	freeHarborManager(HarborManager* pManager);

int		addHarbor(HarborManager* pManager, Harbor* pHarbor);
int		removeHarbor(HarborManager* pManager, Harbor* pHarbor);

Harbor* findHarborByCode(const HarborManager* pManager, const char* code);
Harbor* getHarborFromUser(const HarborManager* pManager);

int		getNumberOfHarbors(const HarborManager* pManager);
void	printHarborManager(const  HarborManager* pManager);
void	printHarborManagerDetails(const  HarborManager* pManager);
#endif // ! __HARBOR_MANAGER__


