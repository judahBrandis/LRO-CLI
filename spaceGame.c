#include "judahAlloy.h"
#include "judahFacility.h"
#include "judahFile.h"
#include "judahMisc.h"
#include <stdio.h>
#include <string.h>

#define DEBUG 0
#define DEFAULT_SAVE_FILE "judahSaveData.txt"

// maximum length of facility name
const int MAX_FACILITY_NAME = 60;
// how many data points are saved in data file
const int SAVE_DATA_SIZE = 5;
// maximum length of user command
const int MAX_COMMAND = 60;

// arguments is number of entered commands and argumentString[i] points to the string of each command, i telling it which command
int main (void) {
    printf("Entering console");
    // variables used for command prompt
    int running = 1;
    char command[MAX_COMMAND];
    char *facilityName = NULL;

    // data taken from save file
    int sol;
    int *saveSol = &sol;
    int facilityNum;
    int *saveFacilityNum = &facilityNum;
    struct facility *facilityList; 
    struct alloy *alloyList;

    // read save file and store data
    printf("\nLoading data");
    FILE *fp = openFile(DEFAULT_SAVE_FILE);
    readFile(fp, saveSol, saveFacilityNum, facilityList, alloyList);
    fp = closeFile(fp);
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