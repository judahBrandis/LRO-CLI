#include "spaceGame.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DEBUG 0

const int MAX_FACILITY_NAME = 60;
// how many data points are saved in data file
const int SAVE_DATA_SIZE = 5;
const int MAX_COMMAND = 60;

// arguments is number of entered commands and argumentString[i] points to the string of each command, i telling it which command
int main (int arguments, char *argumentString[]) {
    printf("Entering console");
    int *saveData = NULL;
    int sol = 0;
    int running = 1;
    char command[MAX_COMMAND];
    char facilityName[MAX_FACILITY_NAME];
    char *findAlloy = NULL;

    int facilityNum = 3;
    struct facility *facilityList = malloc(facilityNum * sizeof(struct facility));
    struct alloy *alloyList = malloc(2 * sizeof(struct alloy));

    facilityList->facilityName = "Alloy Warehouse";
    facilityList->level = 1;
    facilityList->id = 1;
    facilityList->facilityType = ALLOY_WAREHOUSE;
    facilityList->storage = malloc(LEVEL_1_STORAGE * sizeof(struct alloy));

    (facilityList+1)->facilityName = "Command Center";
    (facilityList+1)->level = 1;
    (facilityList+1)->id = 2;
    (facilityList+1)->facilityType = COMMAND_CENTER;
    (facilityList+1)->storage = NULL;

    (facilityList+2)->facilityName = "Alloy Mine";
    (facilityList+2)->level = 1;
    (facilityList+2)->id = 3;
    (facilityList+2)->facilityType = ALLOY_MINE;
    (facilityList+2)->storage = NULL;

    printf("\nLoading data");
    FILE *fp = openFile(argumentString[1]);
    saveData = readFile(fp, SAVE_DATA_SIZE);
    fp = closeFile(fp);

    ////////////////////////////////////////////////////////////// Automate this in the future

    struct alloy testAlloy;
    testAlloy.alloyName = "My Material";
    testAlloy.thermal = 50;
    testAlloy.compressive = 60;
    testAlloy.tensile = 70;
    testAlloy.density = 80;
    testAlloy.A = 10;
    testAlloy.B = 12;
    testAlloy.C = 20;

    struct alloy testAlloy2;
    testAlloy2.alloyName = "My second Material";
    testAlloy2.thermal = 20;
    testAlloy2.compressive = 10;
    testAlloy2.tensile = 40;
    testAlloy2.density = 100;
    testAlloy2.A = 10;
    testAlloy2.B = 11;
    testAlloy2.C = 9;

    *alloyList = testAlloy;
    *(alloyList + 1) = testAlloy2;

    struct alloy testAlloy3;
    testAlloy3.alloyName = "EMPTY";

    struct alloy testAlloy4;
    testAlloy4.alloyName = "EMPTY";

    struct alloy testAlloy5;
    testAlloy5.alloyName = "EMPTY";

    struct alloy *tempList = facilityList->storage;
    *tempList = testAlloy;
    *(tempList + 1) = testAlloy2;
    *(tempList + 2) = testAlloy3;
    *(tempList + 3) = testAlloy4;
    *(tempList + 4) = testAlloy5;

    /////////////////////////////////////////////////////////////////////////////////////////

    printf("Loading data complete\n\nSOL %d", sol);
    // continue running program until exit command is run
    while (running != 0) {
        getCommand(command, sizeof(command));

        if (strcmp(command, "exit") == 0) {
            printf("Saving and exiting...\n");
            running = 0;
        }
        else if (strncmp(command, "print alloy ", 12) == 0) {
            printAlloy(alloyList, command + 12, 2);
        }
        else if (strcmp(command, "facility list") == 0) {
            printFacilities(facilityList, facilityNum);
        }
        else if (strncmp(command, "inventory ", 10) == 0) {
            // Save everything after "inventory " into facilityName
            strcpy(facilityName, command + 10);
            printInventory(facilityList, facilityNum, facilityName);
        }
        else if (strcmp(command, "alloy list") == 0) {
            printAlloys(alloyList, 2);
        }
        else if (strcmp(command, "help") == 0) {
            displayCommands();
        }
        else {
            printf("INVALID COMMAND");
        }
    }
}