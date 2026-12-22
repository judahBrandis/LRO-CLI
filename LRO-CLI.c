#include "judahAlloy.h"
#include "judahFacility.h"
#include "judahFile.h"
#include "judahMisc.h"
#include "buildingTargets.h"
#include "judahBuilding.h"
#include <stdio.h>
#include <string.h>

#define DEBUG 0

// how many data points are saved in data file
const int SAVE_DATA_SIZE = 5;
// maximum length of user command
const int MAX_COMMAND = 60;

// arguments is number of entered commands and argumentString[i] points to the string of each command, i telling it which command
int main (void) {
    // generate a seed once at the very beginning of the program that'll be used for random numbers
    srand((unsigned int)time(NULL));

    printf("Entering console");
    // save data info
    const char *DEFAULT_SAVE_FILE = "judahSaveData.txt";
    struct saveData myData;

    // read 
    printf("\nLoading data");
    myData = readFile(DEFAULT_SAVE_FILE);
    printf("\nLoading data complete\n\nSOL %d", myData.sol);

    // variables used for command prompt
    int running = 1;
    char command[MAX_COMMAND];
    
    // continue running program until exit command is run
    while (running != 0) {
        getCommand(command, sizeof(command));

        if (strcmp(command, "exit") == 0) {
            printf("Saving and exiting...\n");
            running = 0;
        }
        else if (strncmp(command, "print alloy ", 12) == 0) {
            printAlloy(myData.alloys, command + 12, myData.alloyAmount);
        }
        else if (strcmp(command, "facility list") == 0) {
            printFacilities(myData.facilities, myData.facilityAmount);
        }
        else if (strncmp(command, "inventory ", 10) == 0) {
            printInventory(myData.facilities, myData.facilityAmount, command + 10);
        }
        else if (strcmp(command, "alloy list") == 0) {
            printAlloys(myData.alloys, myData.alloyAmount, myData);
        }
        else if (strcmp(command, "end sol") == 0) {
            myData = endSol(myData);
        }
        else if (strcmp(command, "help") == 0) {
            displayCommands();
        }
        else if (strncmp(command, "blueprint ", 10) == 0) {
            char *facilityName = command + 10;
            struct build facilityBlueprint;
            int validFacilityEntry = 0;

            // get the target specs
            if (strcmp(facilityName, "Alloy Warehouse") == 0) {
                facilityBlueprint = WAREHOUSE_BLUEPRINT;
                validFacilityEntry = 1;
            }
            else if (strcmp(facilityName, "Alloy Mine") == 0) {
                facilityBlueprint = MINE_BLUEPRINT;
                validFacilityEntry = 1;
            }
            else {
                printf("Invalid facility entry\n");
                validFacilityEntry = 0;
            }

            // get the alloy info
            if (validFacilityEntry == 1) {
                char alloyName[MAX_ALLOY_NAME];
                printf("Enter alloy name: ");
                getCommand(alloyName, MAX_ALLOY_NAME);

                int found = 0;
                for (int i = 0; i < myData.alloyAmount; i++) {
                    if (strcmp(myData.alloys[i].alloyName, alloyName) == 0) {
                        int cost = calculateCost(myData.alloys[i], facilityBlueprint);
                        printf("\nBuilding %s with %s requires %d alloy.", facilityName, alloyName, cost);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("\n%s not found", alloyName);
                }
            }
        }
        else if (strncmp(command, "build ", 6) == 0) {
            char *facilityName = command + 6;
            struct build facilityBlueprint;
            int validFacilityEntry = 0;

            // get the target specs
            if (strcmp(facilityName, "Alloy Warehouse") == 0) {
                facilityBlueprint = WAREHOUSE_BLUEPRINT;
                validFacilityEntry = 1;
            }
            else if (strcmp(facilityName, "Alloy Mine") == 0) {
                facilityBlueprint = MINE_BLUEPRINT;
                validFacilityEntry = 1;
            }
            else {
                printf("Invalid facility entry\n");
                validFacilityEntry = 0;
            }

            // get the alloy info
            if (validFacilityEntry == 1) {
                char alloyName[MAX_ALLOY_NAME];
                printf("Enter alloy name: ");
                getCommand(alloyName, MAX_ALLOY_NAME);

                int found = 0;
                for (int i = 0; i < myData.alloyAmount; i++) {
                    if (strcmp(myData.alloys[i].alloyName, alloyName) == 0) {
                        myData = build(myData, facilityBlueprint, myData.alloys[i]);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("%s not found", alloyName);
                }
            }
        }
        else if (strncmp(command, "rename alloy ", 13) == 0) {
            char *currentName = command + 13;
            char newAlloyName[MAX_ALLOY_NAME];
            printf("Enter new alloy name: ");
            getCommand(newAlloyName, MAX_ALLOY_NAME);

            myData = renameAlloy(myData, currentName, newAlloyName);
        }
        else if (strcmp(command, "combine alloys") == 0) {
            char alloy1[MAX_ALLOY_NAME];
            int amountAlloy1;
            char alloy2[MAX_ALLOY_NAME];
            int amountAlloy2;
            printf("Enter name of first alloy: ");
            getCommand(alloy1, MAX_ALLOY_NAME);
            printf("Enter amount of first alloy: ");
            scanf("%d", &amountAlloy1);
            while (getchar() != '\n'); // clear leftover input/newline
            printf("Enter name of second alloy: ");
            getCommand(alloy2, MAX_ALLOY_NAME);
            printf("Enter amount of second alloy: ");
            scanf("%d", &amountAlloy2);
            while (getchar() != '\n'); // clear leftover input/newline

            myData = combineAlloys(myData, alloy1, alloy2, amountAlloy1, amountAlloy2);
        }
        else {
            printf("INVALID COMMAND");
        }
    }
}