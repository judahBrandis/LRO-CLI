#include "judahAlloy.h"
#include "judahFacility.h"
#include "judahFile.h"
#include "judahMisc.h"
#include <stdio.h>
#include <string.h>

#define DEBUG 0

// how many data points are saved in data file
const int SAVE_DATA_SIZE = 5;
// maximum length of user command
const int MAX_COMMAND = 60;

// arguments is number of entered commands and argumentString[i] points to the string of each command, i telling it which command
int main (void) {
    printf("Entering console");
    // save data info
    const char *DEFAULT_SAVE_FILE = "judahSaveData.txt";
    struct saveData myData;

    // read 
    printf("\nLoading data");
    myData = readFile(DEFAULT_SAVE_FILE);
    printf("Loading data complete\n\nSOL %d", myData.sol);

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
            printAlloy(myData.alloys, command + 12, 2);
        }
        else if (strcmp(command, "facility list") == 0) {
            printFacilities(myData.facilities, myData.facilityAmount);
        }
        else if (strncmp(command, "inventory ", 10) == 0) {
            printInventory(myData.facilities, myData.facilityAmount, command + 10);
        }
        else if (strcmp(command, "alloy list") == 0) {
            printAlloys(myData.alloys, 2);
        }
        else if (strcmp(command, "help") == 0) {
            displayCommands();
        }
        else {
            printf("INVALID COMMAND");
        }
    }
}