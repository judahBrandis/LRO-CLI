#ifndef JUDAH_MISC_H
#define JUDAH_MISC_H

#include "judahFile.h"
#include <time.h>

// Read single line of input from user
void getCommand(char *buffer, int maxLength);

// display all commands
void displayCommands();

// go to next sol and add alloys from mines to warehouse inventory
struct saveData endSol(struct saveData myData);

// get a list of alloy warehouses
struct facility *alloyWareHouses(struct saveData myData, int *wareHouseNum);

// get a list of alloy mines
struct facility *alloyMines(struct saveData myData, int *alloyNum);

// insert an alloy into a warehouse's inventory. Return NULL if warehouse was full
struct alloy *insertAlloy(struct alloy *inventory, int wareHouseLevel, struct alloy *insertedAlloy);

#endif