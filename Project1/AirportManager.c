#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "AirportManager.h"
#include "General.h"

int	initManager(AirportManager* pManager, const char* fileName)
{
	if (pManager == NULL)
		return 0;

	if (loadManagerFromFile(pManager, fileName))
	{
		//	printf("Succesfully init manager from file\n");
		return FILE_READ_SUCCESS;
	}

	else
	{
		if (List_init(&pManager->AirportsList))
			return USER_INIT;
	}

	return ERROR;
}

int loadManagerFromFile(AirportManager* pManager, const char* fileName)
{
	int numOfAirports;
	FILE* pF = fopen(fileName, "r");
	if (!pF)
	{
		printf("Error open airport manager file\n");
		return ERROR;
	}

	fscanf(pF, "%d", &numOfAirports);
	fgetc(pF);

	for (int i = 0; i < numOfAirports; i++)
	{
		Airport* pPort = getAirportsDataFromFile(pF, numOfAirports);
		if (!pPort)
		{
			fclose(pF);
			return ERROR;
		}
		sortInserted(&pManager->AirportsList, pPort);
	}
	fclose(pF);
	return FILE_READ_SUCCESS;
}

void sortInserted(LIST* pList, Airport* pPort)
{
	NODE* pCurrent = pList->head.next;
	NODE* pPrevNode = &pList->head;

	// travese the linked list to find the position
	while (pCurrent != NULL && strcmp(((Airport*)pCurrent->key)->code, pPort->code) < 0)
	{
		pPrevNode = pCurrent;
		pCurrent = pCurrent->next;
	}

	List_insert(pPrevNode, (void*)pPort);
}

Airport* getAirportsDataFromFile(FILE* pFile, int size)
{
	Airport* pPort = (Airport*)malloc(size * sizeof(Airport));
	if (!pPort)
		return NULL;

	char temp[MAX_STR_LEN];
	myGets(temp, MAX_STR_LEN, pFile);
	pPort->name = getDynStr(temp);

	myGets(temp, MAX_STR_LEN, pFile);
	pPort->country = getDynStr(temp);

	myGets(temp, MAX_STR_LEN, pFile);
	strcpy(pPort->code, temp);

	return pPort;
}

int	addAirport(AirportManager* pManager)
{
	Airport* pPort = (Airport*)calloc(1, sizeof(Airport));
	if (!pPort)
		return 0;

	if (!initAirport(pPort, pManager))
	{
		freeAirport(pPort);
		free(pPort);
		return 0;
	}

	// Sort the list after inserting the airport
	sortInserted(&pManager->AirportsList, pPort);

	return 1;
}

int  initAirport(Airport* pPort, AirportManager* pManager)
{
	printf("\n");
	while (1)
	{

		getAirportCode(pPort->code);
		if (checkUniqeCode(pPort->code, pManager))
			break;

		printf("\nThis code already in use - enter a different code\n");
	}

	return initAirportNoCode(pPort);

}

int saveManagerToFile(AirportManager* pManager, const char* fileName)
{
	FILE* file = fopen(fileName, "w");
	if (!file)
	{
		printf("Error opening save txt file\n");
		fclose(file);
		return 0;
	}
	NODE* pCurrent = pManager->AirportsList.head.next;
	int AirportsCount = getNumOfAirports(pCurrent);
	fprintf(file, "%d\n", AirportsCount);

	while (pCurrent != NULL)
	{
		Airport* pPort = (Airport*)pCurrent->key;
		if (!saveAirportToFile(pPort, file))
		{
			printf("Error saving aiport to file\n");
			fclose(file);
			return 0;
		}
		pCurrent = pCurrent->next;
	}

	fclose(file);
	return 1;

}

Airport* findAirportByCode(const AirportManager* pManager, const char* code)
{

	const NODE* pCurrent = pManager->AirportsList.head.next;
	while (pCurrent != NULL)
	{
		Airport* airport = (Airport*)pCurrent->key;
		if (isAirportCode(airport, code))
			return airport;

		pCurrent = pCurrent->next;
	}

	return NULL;
}

int checkUniqeCode(const char* code, const AirportManager* pManager)
{
	Airport* port = findAirportByCode(pManager, code);

	if (port != NULL)
		return 0;

	return 1;
}

int getNumOfAirports(const NODE* p)
{
	int size = 0;
	while (p != NULL)
	{
		size++;
		p = p->next;
	}

	return size;
}


void	printAirports(const AirportManager* pManager)
{
	NODE* pCurrent = pManager->AirportsList.head.next;
	int size = getNumOfAirports(pCurrent);

	printf("there are %d airports\n\n", size);
	while (pCurrent != NULL)
	{
		Airport* pPort = (Airport*)pCurrent->key;
		printAirport(pPort);
		//printf("\n");
		pCurrent = pCurrent->next;
	}
}

void	freeManager(AirportManager* pManager)
{
	freeAirportArr(pManager);
}

void freeAirportArr(AirportManager* pManager) {
	NODE* pCurrent = pManager->AirportsList.head.next;
	while (pCurrent != NULL) {
		NODE* next = pCurrent->next; // saving next node address before free
		Airport* pPort = (Airport*)pCurrent->key;
		freeAirport(pPort); // Assuming this function properly frees airport memory
		free(pCurrent);     // Free the node itself
		pCurrent = next;    // Move to the next node
	}

	// After deleting all nodes, set the head pointer to NULL to mark the list as empty
	pManager->AirportsList.head.next = NULL;
}
