#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Flight.h"
#include "General.h"


void	initFlight(Flight* pFlight, Plane* thePlane, const AirportManager* pManager)
{
	Airport* pPortOr = setAiportToFlight(pManager, "Enter code of origin airport:");
	strcpy(pFlight->sourceCode, pPortOr->code);
	int same;
	Airport* pPortDes;
	do {
		pPortDes = setAiportToFlight(pManager, "\nEnter code of destination airport:");
		same = isSameAirport(pPortOr, pPortDes);
		if (same)
			printf("Same origin and destination airport\n");
	} while (same);
	strcpy(pFlight->destCode, pPortDes->code);
	pFlight->flightPlane = *thePlane;
	getCorrectDate(&pFlight->date);
}

int		isFlightFromSourceAirport(const Flight* pFlight, const char* code)
{
	if (strcmp(pFlight->sourceCode, code) == 0)
		return 1;

	return 0;
}


int		isFlightToDestAirport(const Flight* pFlight, const char* code)
{
	if (strcmp(pFlight->destCode, code) == 0)
		return 1;

	return 0;


}

int		isPlaneTypeInFlight(const Flight* pFlight, ePlaneType type)
{
	return (pFlight->flightPlane.type == type);
}


void	printFlight(const Flight* pFlight)
{
	printf("Flight From %s To %s\t", pFlight->sourceCode, pFlight->destCode);
	printDate(&pFlight->date);
	printf("\t");
	printPlane(&pFlight->flightPlane);
}

Airport* setAiportToFlight(const AirportManager* pManager, const char* msg)
{
	char code[MAX_STR_LEN];
	Airport* port;
	do
	{
		printf("%s\t", msg);
		getAirportCode(code);
		port = findAirportByCode(pManager, code);
		if (port == NULL)
			printf("No airport with this code - try again\n");
	} while (port == NULL);

	return port;
}

int readPlaneSerialFromFile(FILE* pFile, Plane* planeArr, Flight* pFlight, int planeSize)
{
	Plane* pPLane;

	if (fread(&(pFlight->flightPlane.serialNum), sizeof(int), 1, pFile) != 1)
		return 0;

	pPLane = findPlaneBySN(planeArr, planeSize, pFlight->flightPlane.serialNum);
	if (!pPLane)
		return 0;

	pFlight->flightPlane.type = pPLane->type;
	return 1;
}

int saveFlightToFile(Flight* pF, FILE* fp)
{
	if (!writeCodeToFIle(pF->sourceCode, fp, IATA_LENGTH))
		return 0;

	if (!writeCodeToFIle(pF->destCode, fp, IATA_LENGTH))
		return 0;

	if (!writeIntToFile(pF->flightPlane.serialNum, fp, "Error saving serial to bFile\n"))
	{
		return 0;
	}

	if (!saveDateToFile(&pF->date, fp))
		return 0;

	return 1;
}

int writeCodeToFIle(char* code, FILE* fp, int size)
{
	for (int i = 0; i < size; i++)
		if (!fputc(code[i], fp))
			return 0;

	return 1;
}

int compareFlightBySourceCode(const void* f1, const void* f2)
{
	const Flight* flight1 = *(const Flight**)f1;
	const Flight* flight2 = *(const Flight**)f2;

	return strcmp(flight1->sourceCode, flight2->sourceCode);

}

int compareFlightByDestCode(const void* f1, const void* f2)
{

	const Flight* flight1 = *(const Flight**)f1;
	const Flight* flight2 = *(const Flight**)f2;

	return strcmp(flight1->destCode, flight2->destCode);

}

int compareFlightByDate(const void* f1, const void* f2)
{

	const Flight* pFlight1 = *(const Flight**)f1;
	const Flight* pFlight2 = *(const Flight**)f2;

	return compareDate(&pFlight1->date, &pFlight2->date);
}