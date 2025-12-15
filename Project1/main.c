#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "General.h"
#include "main.h"


int main()
{

	AirportManager	manager = { 0 };
	Airline			company = { 0 };

	int stop = 0;
	

	do
	{
		int opt = showMainMenu();

		switch (opt)
		{
		case 0:
			if (!addAirport(&manager))
				printf("Error adding airport\n");
			break;

		case 1:
			if (!addPlane(&company))
				printf("Error adding plane\n");
			break;

		case 2:
			if (!addFlight(&company, &manager))
				printf("Error adding flight\n");
			break;

		case 3:
			printCompany(&company);
			break;

		case 4:
			printAirports(&manager);
			break;

		case 5:
			doPrintFlightsWithPlaneType(&company);
			break;

		case 6:
			sortFlight(&company);
			break;

		case 7:
			findFlight(&company);
			break;

		case -1:
			stop = 1;
			break;

		default:
			printf("Wrong option\n\n");
			break;
		}
	} while (!stop);

	saveManagerToFile(&manager, MANAGER_FILE_NAME_DST);
	saveAirlineToFile(&company, AIRLINE_FILE_NAME_DST);


	freeManager(&manager);
	freeCompany(&company);

	system("pause");
	return 0;
}

int showMainMenu()
{
	int opt;
	printf("Please choose one of the following options\n");
	printf("0 - Add Airport\n");
	printf("1 - Add Plane\n");
	printf("2 - Add Flight\n");
	printf("3 - Print Airline\n");
	printf("4 - Print all Airports\n");
	printf("5 - Print all Flights with plane type\n");
	printf("6 - Sort Flight\n");
	printf("7 - Find Flight\n");
	printf("-1 - Quit\n");
	scanf("%d", &opt);
	getchar();
	return opt;
}


int initManagerAndAirline(AirportManager* pManager, Airline* pCompany)
{

	int res = initManager(pManager, MANAGER_FILE_NAME_SRC);
	if (!res)
		return 0;

	if (res == FILE_READ_SUCCESS)
		initAirlineFromFile(pCompany, pManager, AIRLINE_FILE_NAME_SRC);
	else
		initAirline(pCompany);

	return 1;
}