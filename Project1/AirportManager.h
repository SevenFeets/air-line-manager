#ifndef __AIR_MANAGER__
#define __AIR_MANAGER__

#include "Airport.h"
#include "list.h"

#define ERROR 0
#define FILE_READ_SUCCESS 1
#define USER_INIT 2

typedef struct
{
	LIST AirportsList;

}AirportManager;

int		initManager(AirportManager* pManager, const char* fileName);
int 	loadManagerFromFile(AirportManager* pManager, const char* fileName);
int		addAirport(AirportManager* pManager);
int		initAirport(Airport* pPort, AirportManager* pManager);
Airport* findAirportByCode(const AirportManager* pManager, const char* code);
int		checkUniqeCode(const char* code, const AirportManager* pManager);
void	printAirports(const AirportManager* pManager);
void	freeManager(AirportManager* pManager);
void	freeAirportArr(AirportManager* pManager);
void 	sortInserted(LIST* pList, Airport* pPort);
int 	getNumOfAirports(const NODE* p);
Airport* getAirportsDataFromFile(FILE* pFile, int size);
int 	saveManagerToFile(AirportManager* pManager, const char* fileName);
#endif