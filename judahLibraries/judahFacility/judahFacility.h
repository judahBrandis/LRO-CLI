#ifndef JUDAH_FACILITY_H
#define JUDAH_FACILITY_H

#include "judahAlloy.h"
#include "judahFile.h"
#include "judahMisc.h"
#include <stdio.h>

// alloy warehouse storages depending on level
#define LEVEL_1_STORAGE 10
#define LEVEL_2_STORAGE 20

// maximum characters in a facility's name
#define MAX_FACILITY_NAME 60

// produciton of alloy per sol for an alloy mine based on level
#define ALLOY_PRODUCTION_LEVEL_1 1
#define ALLOY_PRODUCTION_LEVEL_2 2

enum {ALLOY_WAREHOUSE, COMMAND_CENTER, ALLOY_MINE};

struct facility {
    char facilityName[MAX_FACILITY_NAME];
    int level;
    int id;
    int facilityType;
    void *storage;
};

struct alloy;
struct saveData;

// print all of the facilities that the player has
void printFacilities(struct facility *facilityList, int facilityNum);

// display the facility's information
void printInventory(struct facility *facilityList, int facilityNum, char *facilityName);

// find quantity of a given alloy in inventory
int quantityAlloy(struct saveData myData, struct alloy desiredAlloy);

// remove a given amount of a specific alloy from inventory
struct saveData removeAlloy(struct saveData myData, struct alloy removedAlloy, int alloyAmount);

// insert an alloy into inventory if space is available
struct saveData placeAlloy(struct saveData myData, struct alloy insertAlloy);

#endif