#include "judahFacility.h"
#include "judahAlloy.h"
#include <stdio.h>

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
                if (strcmp(alloyInventory->alloyName, "EMPTY") == 0)
                    printf("\nEMPTY                | N/A | N/A | N/A | N/A");
                else {
                    printf("\n%-20s | %-3d | ", alloyInventory->alloyName, alloyInventory->thermal + bonus(alloyInventory->A, alloyInventory->B));
                    printf("%-3d | %-3d | %-3d", alloyInventory->compressive + bonus(alloyInventory->B, alloyInventory->C), alloyInventory->tensile + bonus(alloyInventory->A, alloyInventory->C), alloyInventory->density + minBonus(alloyInventory->A, alloyInventory->B, alloyInventory->C));
                }
                for (int j = 1; j < LEVEL_1_STORAGE; j++) {
                    if (strcmp((alloyInventory+j)->alloyName, "EMPTY") == 0)
                        printf("\nEMPTY                | N/A | N/A | N/A | N/A");
                    else {
                        printf("\n%-20s | %-3d | ", (alloyInventory+j)->alloyName, (alloyInventory+j)->thermal + bonus((alloyInventory+j)->A, (alloyInventory+j)->B));
                        printf("%-3d | %-3d | %-3d", (alloyInventory+j)->compressive + bonus((alloyInventory+j)->B, (alloyInventory+j)->C), (alloyInventory+j)->tensile + bonus((alloyInventory+j)->A, (alloyInventory+j)->C), (alloyInventory+j)->density + minBonus((alloyInventory+j)->A, (alloyInventory+j)->B, (alloyInventory+j)->C));
                    }
                }
            }
        }
}