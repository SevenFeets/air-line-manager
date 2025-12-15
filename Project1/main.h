#ifndef __MAIN__
#define __MAIN__

#include "AirportManager.h"
#include "Airline.h"

int initManagerAndAirline(AirportManager* pManager, Airline* pCompany);
int showMainMenu();

#define MANAGER_FILE_NAME_SRC "airport_authority.txt"
#define AIRLINE_FILE_NAME_SRC "airline.bin"

#define MANAGER_FILE_NAME_DST "airport_authority_out.txt"
#define AIRLINE_FILE_NAME_DST "airline_out.bin"


#endif