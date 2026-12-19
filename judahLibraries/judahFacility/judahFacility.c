#include "judahFacility.h"

// print all of the facilities that the player has
void printFacilities(struct facility *facilityList, int facilityNum) {
    printf("%s (Lvl%d)", facilityList->facilityName, facilityList->level);
    for (int i = 1; i < facilityNum; i++)
        printf("\n%s (Lvl%d)", (facilityList+i)->facilityName, (facilityList+i)->level);
    return;
}

// display the facility's information
void printInventory(struct facility *facilityList, int facilityNum, char *facilityName) {
    for (int i = 0; i < facilityNum; i++) 
        if (strcmp((facilityList+i)->facilityName, facilityName) == 0) {
            if ((facilityList+i)->level == 1) {
                printf("Alloy Name           | THR | COS | TES | DE");
                struct alloy *alloyInventory = (facilityList+i)->storage;
                if (strcmp(alloyInventory->alloyName, "N/A") == 0)
                    printf("\nN/A                  | N/A | N/A | N/A | N/A");
                else {
                    printf("\n%-20s | %-3d | ", alloyInventory->alloyName, alloyInventory->thermal + bonus(alloyInventory->A, alloyInventory->B));
                    printf("%-3d | %-3d | %-3d", alloyInventory->compressive + bonus(alloyInventory->B, alloyInventory->C), alloyInventory->tensile + bonus(alloyInventory->A, alloyInventory->C), alloyInventory->density + minBonus(alloyInventory->A, alloyInventory->B, alloyInventory->C));
                }
                for (int j = 1; j < LEVEL_1_STORAGE; j++) {
                    if (strcmp((alloyInventory+j)->alloyName, "N/A") == 0)
                        printf("\nN/A                  | N/A | N/A | N/A | N/A");
                    else {
                        printf("\n%-20s | %-3d | ", (alloyInventory+j)->alloyName, (alloyInventory+j)->thermal + bonus((alloyInventory+j)->A, (alloyInventory+j)->B));
                        printf("%-3d | %-3d | %-3d", (alloyInventory+j)->compressive + bonus((alloyInventory+j)->B, (alloyInventory+j)->C), (alloyInventory+j)->tensile + bonus((alloyInventory+j)->A, (alloyInventory+j)->C), (alloyInventory+j)->density + minBonus((alloyInventory+j)->A, (alloyInventory+j)->B, (alloyInventory+j)->C));
                    }
                }
            }
        }
}

// find quantity of a given alloy in inventory
int quantityAlloy(struct saveData myData, struct alloy desiredAlloy) {
    int warehouseAmount;
    int alloyAmount = 0;
    struct facility *warehouseList = alloyWareHouses(myData, &warehouseAmount);
    // check all of the warehouses
    for (int i = 0; i < warehouseAmount; i++) {
        // check all of inventory for each warehouse
        int warehouseStorage = ((warehouseList+i)->level == 1) ? LEVEL_1_STORAGE : LEVEL_2_STORAGE;
        struct alloy *warehouseInventory = (warehouseList+i)->storage;
        for (int j = 0; j < warehouseStorage; j++) {
            if (strcmp((warehouseInventory+j)->alloyName, desiredAlloy.alloyName) == 0)
                alloyAmount++;
        }
    }
    free(warehouseList);
    return alloyAmount;
}

// remove a given amount of a specific alloy from inventory
struct saveData removeAlloy(struct saveData myData, struct alloy removedAlloy, int alloyAmount) {
    int warehouseAmount;
    int removed = 0;
    struct facility *warehouseList = alloyWareHouses(myData, &warehouseAmount);
    // check all warehouses
    for (int i = 0; i < warehouseAmount; i++) {
        // check storage for the alloy
        int warehouseStorage = ((warehouseList+i)->level == 1) ? LEVEL_1_STORAGE : LEVEL_2_STORAGE;
        struct alloy *warehouseInventory = (warehouseList+i)->storage;
        for (int j = 0; j < warehouseStorage; j++) {
            if (strcmp((warehouseInventory+j)->alloyName, removedAlloy.alloyName) == 0) {
                strcpy((warehouseInventory+j)->alloyName, "N/A");
                removed++;
                if (removed >= alloyAmount) {
                    free(warehouseList);
                    return myData;
                }
            }
        }
    }
    // shouldn't ever happen, but just in case
    free(warehouseList);
    return myData;
}

// insert an alloy into inventory if space is available
struct saveData placeAlloy(struct saveData myData, struct alloy insertAlloy) {
    int warehouseNum;
    struct facility *warehouseList = alloyWareHouses(myData, &warehouseNum);

    // go warehouse by warehouse
    for (int i = 0; i < warehouseNum; i++) {
        int warehouseSize = ((warehouseList+i)->level == 1) ? LEVEL_1_STORAGE : LEVEL_2_STORAGE;
        struct alloy *inventory = (warehouseList+i)->storage;
        for (int j = 0; j < warehouseSize; j++) {
            if (strcmp((inventory+j)->alloyName, "N/A") == 0) {
                *(inventory+j) = insertAlloy;
                free(warehouseList);
                return myData;
            }
        }
    }
    printf("%s could not be stored as inventory is full", insertAlloy.alloyName);
    free(warehouseList);
    return myData;
}