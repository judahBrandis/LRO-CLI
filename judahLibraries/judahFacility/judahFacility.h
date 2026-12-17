#ifndef JUDAH_FACILITY_H
#define JUDAH_FACILITY_H

#include "judahAlloy.h"
#include <stdio.h>

#define LEVEL_1_STORAGE 5
#define LEVEL_2_STORAGE 10
#define MAX_FACILITY_NAME 60

enum {ALLOY_WAREHOUSE, COMMAND_CENTER, ALLOY_MINE};

struct facility {
    char facilityName[MAX_FACILITY_NAME];
    int level;
    int id;
    int facilityType;
    void *storage;
};

// print all of the facilities that the player has
void printFacilities(struct facility *facilityList, int facilityNum);

// display the facility's information
void printInventory(struct facility *facilityList, int facilityNum, char *facilityName);

#endif