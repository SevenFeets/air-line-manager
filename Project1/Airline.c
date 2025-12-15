#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Airline.h"
#include "Airport.h"
#include "General.h"
#include "fileHelper.h"

char* sortOptStr[eNofSortOpt] = {
	"None","Source Code", "Dest Code" , "Date" };

int initAirlineFromFile(Airline* pComp, AirportManager* pManager, const char* pFile)
{
	if (loadAirlineFromFile(pComp, pManager, pFile))
	{
		return 1;
	}

	return 0;
}

void	initAirline(Airline* pComp)
{
	//printf("-----------  Init Airline\n");
	pComp->name = getStrExactName("Enter Airline name");
	pComp->flightArr = NULL;
	pComp->flightCount = 0;
	pComp->planeArr = NULL;
	pComp->planeCount = 0;
	//pComp->sortOpt = eNone; // not sorted

}

int loadAirlineFromFile(Airline* pComp, AirportManager* pManager, const char* fileName)
{
	FILE* pF = fopen(fileName, "rb");
	// check opening file success
	if (!pF)
	{
		printf("Error reading bin file\n");
		return 0;
	}
	pComp->flightArr = NULL;
	// reading airline name from file
	pComp->name = readStringFromFile(pF, "Error reading company name\n");
	if (!pComp->name)
	{
		fclose(pF);
		return 0;
	}
	// reading number of planes from file
	if (!readIntFromFile(&pComp->planeCount, pF, "Error reading plane count\n"))
	{
		fclose(pF);
		return 0;
	}
	// checking for planes number and allocating necessary memory 
	if (pComp->planeCount > 0)
	{
		pComp->planeArr = (Plane*)malloc(pComp->planeCount * sizeof(Plane));
		if (!pComp->planeArr)
		{
			printf("PLane arr memory allocation error\n");
			fclose(pF);
			return 0;
		}
	}
	else
		pComp->planeArr = NULL;

	// traversing plane count and reading each plane serial and type
	for (int i = 0; i < pComp->planeCount; i++)
	{
		if (!loadPlaneFromFile(&pComp->planeArr[i], pF))
		{
			fclose(pF);
			return 0;
		}
	}

	// reading number of flights
	if (!readIntFromFile(&pComp->flightCount, pF, "Error reading number of flights\n"))
	{
		fclose(pF);
		return 0;
	}
	// if 1 or more flights, allocating memory
	if (pComp->flightCount > 0)
	{
		pComp->flightArr = (Flight**)malloc(pComp->flightCount * sizeof(Flight*));
		if (!pComp->flightArr)
		{
			printf("Flight** allocation error\n");
			fclose(pF);
			return 0;
		}
	}

	// traversing flights and reading each flight source/dest code, serial, date
	for (int i = 0; i < pComp->flightCount; i++)
	{
		// allocating memory for each flight
		pComp->flightArr[i] = (Flight*)calloc(1, sizeof(Flight));
		if (!pComp->flightArr[i])
		{
			printf("Flight* allocation error\n");
			fclose(pF);
			return 0;
		}
		// reading each flight from file
		if (!loadFlightFromFile(pComp, pComp->flightArr[i], pF, pManager, pComp->planeCount))
		{
			for (int j = 0; j < i; j++)
				free(pComp->flightArr[j]);
			free(pComp->flightArr);
			fclose(pF);
			return 0;
		}
	}

	fclose(pF);
	return 1;
}

int loadFlightFromFile(Airline* pComp, Flight* pFlight, FILE* pFile, const AirportManager* pManager, int planeSize)
{
	if (fread(pFlight->sourceCode, sizeof(char), IATA_LENGTH, pFile) != IATA_LENGTH) {
		printf("Error reading source code\n");
		return 0;
	}
	//pFlight->sourceCode[IATA_LENGTH] = '\0'; // Null-terminate the string

	if (findAirportByCode(pManager, pFlight->sourceCode) == NULL)
	{
		printf("source code %s not found\n", pFlight->sourceCode);
		return 0;
	}

	if (fread(pFlight->destCode, sizeof(char), IATA_LENGTH, pFile) != IATA_LENGTH) {
		printf("Error reading destination code\n");
		return 0;
	}
	//pFlight->destCode[IATA_LENGTH] = '\0'; // Null-terminate the string

	if (findAirportByCode(pManager, pFlight->destCode) == NULL)
	{
		printf("Dest code %s not found\n", pFlight->destCode);
	}
	// 	---------------OK

	if (!readPlaneSerialFromFile(pFile, pComp->planeArr, pFlight, planeSize))
	{
		printf("Error reading plane serial number\n");
		return 0;
	}

	// Read date
	if (!loadDateFromFile(&pFlight->date, pFile))
	{
		printf("Error reading date\n");
		return 0;
	}

	return 1;
}


int		saveAirlineToFile(const Airline* pComp, const char* fileName)
{
	FILE* file = fopen(fileName, "wb");
	if (!file)
	{
		printf("Error opening bin file to write\n");
		return 0;
	}
	// saving airline name
	if (!writeStringToFile(pComp->name, file, "Error saving company name\n"))
	{
		fclose(file);
		return 0;
	}
	// saving total number of planes
	if (!writeIntToFile(pComp->planeCount, file, "erorr saving planes count\n"))
	{
		fclose(file);
		return 0;
	}
	// saving planes
	for (int i = 0; i < pComp->planeCount; i++)
	{
		if (!savePlaneToFile(&pComp->planeArr[i], file))
		{
			printf("Error saving plane to file\n");
			fclose(file);
			return 0;
		}
	}

	if (!writeIntToFile(pComp->flightCount, file, "errror saving flights count\n"))
	{
		fclose(file);
		return 0;
	}

	// saving flighs
	for (int i = 0; i < pComp->flightCount; i++)
	{
		if (!saveFlightToFile(pComp->flightArr[i], file))
		{
			fclose(file);
			return 0;
		}
	}
	fclose(file);
	return 1;
}

int	addFlight(Airline* pComp, const AirportManager* pManager)
{
	NODE* pCurrent = pManager->AirportsList.head.next;
	int size = getNumOfAirports(pCurrent);

	if (size < 2)
	{
		printf("There are not enough airport to set a flight\n");
		return 0;
	}
	if (pComp->planeCount == 0)
	{
		printf("There is no plane in company\n");
		return 0;
	}

	Flight* pFlight = (Flight*)calloc(1, sizeof(Flight));
	if (!pFlight)
		return 0;

	Plane* thePlane = FindAPlane(pComp);
	printAirports(pManager);
	initFlight(pFlight, thePlane, pManager);

	pComp->flightArr = (Flight**)realloc(pComp->flightArr, (pComp->flightCount + 1) * sizeof(Flight*));
	if (!pComp->flightArr)
	{
		free(pFlight);
		return 0;
	}
	pComp->flightArr[pComp->flightCount] = pFlight;
	pComp->flightCount++;
	return 1;
}

int		addPlane(Airline* pComp)
{
	pComp->planeArr = (Plane*)realloc(pComp->planeArr, (pComp->planeCount + 1) * sizeof(Plane));
	if (!pComp->planeArr)
		return 0;
	initPlane(&pComp->planeArr[pComp->planeCount], pComp->planeArr, pComp->planeCount);
	pComp->planeCount++;
	return 1;
}

void	findFlight(const Airline* pComp)
{
	int(*compare)(const void* a1, const void* a2) = NULL;
	Flight f = { 0 };
	Flight* pFlight = &f;
	char* code;

	switch (pComp->sortOpt)
	{
	case eNone:
		break;
	case eSourceCode:
		code = getStrExactName("Origin:      Enter airport code  - 3 UPPER CASE letters");
		strcpy(f.sourceCode, code);
		compare = compareFlightBySourceCode;
		break;

	case eDestCode:
		code = getStrExactName("Destination:      Enter airport code  - 3 UPPER CASE letters");
		strcpy(f.destCode, code);
		compare = compareFlightByDestCode;
		break;

	case eDate:
		getCorrectDate(&f.date);
		compare = compareFlightByDate;
		break;

	case eNofSortOpt:
		break;
	}

	if (compare != NULL)
	{
		Flight** pF = bsearch(&pFlight, pComp->flightArr, pComp->flightCount, sizeof(Flight*), compare);
		if (pF == NULL)
			printf("\nFlight was not found\n");
		else
		{
			printf("\nFlight found, ");
			printFlight(*pF);
		}
	}
	else
	{
		printf("\nThe search cannot be performed, array not sorted");
	}
}

void	sortFlight(Airline* pComp)
{
	pComp->sortOpt = showSortMenu();
	int(*compare)(const void* air1, const void* air2) = NULL;

	switch (pComp->sortOpt)
	{
	case eNone:
		break;
	case eSourceCode:
		compare = compareFlightBySourceCode;
		break;
	case eDestCode:
		compare = compareFlightByDestCode;
		break;
	case eDate:
		compare = compareFlightByDate;
		break;
	case eNofSortOpt:
		break;
	}

	if (compare != NULL)
		qsort(pComp->flightArr, pComp->flightCount, sizeof(Flight*), compare);
}

eSortOption showSortMenu()
{
	int opt;
	printf("\nBase on what field do you want to sort?\n");
	do {
		for (int i = 1; i < eNofSortOpt; i++)
			printf("Enter %d for %s\n", i, sortOptStr[i]);
		scanf("%d", &opt);
	} while (opt < 1 || opt >= eNofSortOpt);

	return (eSortOption)opt;
}

Plane* FindAPlane(Airline* pComp)
{
	printf("Choose a plane from list, type its serial Number\n");
	printPlanesArr(pComp->planeArr, pComp->planeCount);
	int sn;
	Plane* temp = NULL;
	do {
		scanf("%d", &sn);
		temp = findPlaneBySN(pComp->planeArr, pComp->planeCount, sn);
		if (!temp)
			printf("No plane with that serial number! Try again!\n");
	} while (temp == NULL);

	return temp;
}


void printCompany(const Airline* pComp)
{
	printf("Airline %s\n", pComp->name);
	printf("\n -------- Has %d planes\n", pComp->planeCount);
	printPlanesArr(pComp->planeArr, pComp->planeCount);
	printf("\n\n -------- Has %d flights\n", pComp->flightCount);
	printFlightArr(pComp->flightArr, pComp->flightCount);
}

void	printFlightArr(Flight** arr, int size)
{
	for (int i = 0; i < size; i++)
		printFlight(arr[i]);
}

void	printPlanesArr(Plane* arr, int size)
{
	for (int i = 0; i < size; i++)
		printPlane(&arr[i]);
}

void	doPrintFlightsWithPlaneType(const Airline* pComp)
{
	ePlaneType type = getPlaneType();
	int count = 0;
	printf("Flights with plane type %s:\n", GetPlaneTypeStr(type));
	for (int i = 0; i < pComp->flightCount; i++)
	{
		if (isPlaneTypeInFlight(pComp->flightArr[i], type))
		{
			printFlight(pComp->flightArr[i]);
			count++;
		}
	}
	if (count == 0)
		printf("Sorry - could not find a flight with plane type %s:\n", GetPlaneTypeStr(type));
	printf("\n");
}

void	freeFlightArr(Flight** arr, int size)
{
	for (int i = 0; i < size; i++)
		free(arr[i]);
}

// void	freePlanes(Plane* arr, int size)
// {
// 	for (int i = 0; i < size; i++)
// 		freePlane(&arr[i]);
// }

void	freeCompany(Airline* pComp)
{
	freeFlightArr(pComp->flightArr, pComp->flightCount);
	free(pComp->flightArr);
	free(pComp->planeArr);
	free(pComp->name);
}