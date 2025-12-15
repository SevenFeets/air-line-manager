#ifndef __COMP__
#define __COMP__

#include "Flight.h"
#include "AirportManager.h"

typedef enum { eNone, eSourceCode, eDestCode, eDate, eNofSortOpt } eSortOption;
extern char* sortOptStr[eNofSortOpt];

typedef struct
{
	char* name;
	int			flightCount;
	Flight** flightArr;
	int			planeCount;
	Plane* planeArr;
	eSortOption	sortOpt;

}Airline;

void	initAirline(Airline* pComp);
int 	initAirlineFromFile(Airline* pComp, AirportManager* pManager, const char* pFile);
int 	loadAirlineFromFile(Airline* pComp, AirportManager* pManager, const char* fileName);
int 	loadFlightFromFile(Airline* pComp, Flight* pFlight, FILE* pFile, const AirportManager* pManager, int planeSize);

int		saveAirlineToFile(const Airline* pComp, const char* fileName);
int		addFlight(Airline* pComp, const AirportManager* pManager);
int		addPlane(Airline* pComp);
Plane* FindAPlane(Airline* pComp);
void	printCompany(const Airline* pComp);
void	printFlightArr(Flight** arr, int size);
void	printPlanesArr(Plane* arr, int size);
void	doPrintFlightsWithPlaneType(const Airline* pComp);
void	freeFlightArr(Flight** arr, int size);
void	freePlanes(Plane* arr, int size);
void	freeCompany(Airline* pComp);
eSortOption showSortMenu();
void	findFlight(const Airline* pComp);
void	sortFlight(Airline* pComp);

#endif

