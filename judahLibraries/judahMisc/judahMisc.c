#include <string.h>
#include <stdio.h>
#include "judahMisc.h"

// Read single line of input from user
void getCommand(char *buffer, int maxLength) {
    printf("\n> ");
    if (fgets(buffer, maxLength, stdin) != NULL) {
        // Remove the trailing newline '\n' that fgets keeps
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// display all commands
void displayCommands() {
    printf("help                        {Display all available commands\n");
    printf("exit                        {Save and stop the application\n");
    printf("alloy list                  {Display all saved alloys\n");
    printf("facility list               {Display all facilities\n");
    printf("print alloy [alloy name]    {Display all properties of a specific alloy\n");
    printf("inventory [facility name]   {Display all of the alloys in an alloy warehouse\n");
    printf("end sol                     {End current sol and go to next. Mines produce alloy\n");
    printf("blueprint [facility name]   {Leads to prompt where [ally name] is entered.\n");
    printf("                            [How much of an alloy is required for a facility to be built\n");
    printf("build [facility name]       {Leads to prompt where [ally name] is entered.\n");
    printf("                            [Builds a facility if the user has enough alloy\n");
    printf("rename alloy [alloy name]   {Leads to prompt where [ally name] is entered for new alloy name.\n");
    printf("                            [Renames an alloy");
    return;
}

// go to next sol and add alloys from mines to warehouse inventory
struct saveData endSol(struct saveData myData) {
    // increase and print new sol
    printf("New sol: %d", ++myData.sol);

    // add alloy from mines to inventory if inventory is available
    struct facility *mineList = myData.facilities;
    
    // search for alloy mines
    for (int i = 0; i < myData.facilityAmount; i++) {
        if((mineList+i)->facilityType == ALLOY_MINE) {
            // search for available inventory space and add alloy for each alloy production
            int productionRate = ((mineList+i)->level == 1) ? ALLOY_PRODUCTION_LEVEL_1 : ALLOY_PRODUCTION_LEVEL_2;
            for (int j = 0; j < productionRate; j++) {
                int warehouseAmount;
                struct facility *wareHouse = alloyWareHouses(myData, &warehouseAmount);
                int stored = 0;
                for (int k = 0; k < warehouseAmount; k++) {
                    struct alloy *alloyInventory;
                    alloyInventory = insertAlloy((wareHouse+k)->storage, (wareHouse+k)->level, (mineList+i)->storage);
                    if (alloyInventory != NULL) {
                        (wareHouse+k)->storage = alloyInventory;
                        stored = 1;
                        break;
                    }
                }
                // if all fails then no space in inventory can be found
                if (stored == 0) {
                    struct alloy *unsavedAlloy = (mineList+i)->storage;
                    printf("\nCouldn't store %s as there was no space in any warehouse", unsavedAlloy->alloyName);
                }
                free(wareHouse);
            }
        }
    }
    return myData;
}

// get a list of alloy warehouses
struct facility *alloyWareHouses(struct saveData myData, int *wareHouseNum) {
    struct facility *facilityList = myData.facilities;
    *wareHouseNum = 0;

    // get number of warehouses
    for (int i = 0; i < myData.facilityAmount; i++) 
        if ((facilityList+i)->facilityType == ALLOY_WAREHOUSE)
            (*wareHouseNum)++;

    // create list of just warehouses
    struct facility *wareHouseList = malloc(*wareHouseNum * sizeof(struct facility));
    int w = 0;
    for (int i = 0; i < myData.facilityAmount; i++)
        // copy over the warehouse info warehouse by warehouse
        if ((facilityList+i)->facilityType == ALLOY_WAREHOUSE) {
            strcpy((wareHouseList+w)->facilityName, (facilityList+i)->facilityName);
            (wareHouseList+w)->level = (facilityList+i)->level;
            (wareHouseList+w)->id = (facilityList+i)->id;
            (wareHouseList+w)->facilityType = (facilityList+i)->facilityType;
            (wareHouseList+w)->storage = (facilityList+i)->storage;
            w++;
        }
    return wareHouseList;
}

// get a list of alloy mines
struct facility *alloyMines(struct saveData myData, int *alloyNum) {
    struct facility *facilityList = myData.facilities;
    *alloyNum = 0;

    // get number of mines
    for (int i = 0; i < myData.facilityAmount; i++) 
        if ((facilityList+i)->facilityType == ALLOY_MINE)
            (*alloyNum)++;

    // create list of just warehouses
    struct facility *wareHouseList = malloc(*alloyNum * sizeof(struct facility));
    int w = 0;
    for (int i = 0; i < myData.facilityAmount; i++)
        // copy over the warehouse info warehouse by warehouse
        if ((facilityList+i)->facilityType == ALLOY_MINE) {
            strcpy((wareHouseList+w)->facilityName, (facilityList+i)->facilityName);
            (wareHouseList+w)->level = (facilityList+i)->level;
            (wareHouseList+w)->id = (facilityList+i)->id;
            (wareHouseList+w)->facilityType = (facilityList+i)->facilityType;
            (wareHouseList+w)->storage = (facilityList+i)->storage;
            w++;
        }
    return wareHouseList;
}

// insert an alloy into a warehouse's inventory. Return NULL if warehouse was full
struct alloy *insertAlloy(struct alloy *inventory, int wareHouseLevel, struct alloy *insertedAlloy) {
    int inventorySize = (wareHouseLevel == 1) ? LEVEL_1_STORAGE : LEVEL_2_STORAGE;
    for (int i = 0; i < inventorySize; i++) {
        // if spot in inventory is empty, then place the alloy there and end function
        if (strcmp((inventory+i)->alloyName, "N/A") == 0) {
            strcpy((inventory+i)->alloyName, insertedAlloy->alloyName);
            (inventory+i)->thermal = insertedAlloy->thermal;
            (inventory+i)->compressive = insertedAlloy->compressive;
            (inventory+i)->tensile = insertedAlloy->tensile;
            (inventory+i)->density = insertedAlloy->density;
            (inventory+i)->A = insertedAlloy->A;
            (inventory+i)->B = insertedAlloy->B;
            (inventory+i)->C = insertedAlloy->C;
            return inventory;
        }
    }
    // returns NULL if no empty spaces were found in the inventory
    return NULL;
}