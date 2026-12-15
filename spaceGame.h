#include <stdio.h>

#define LEVEL_1_STORAGE 5

struct alloy {
    char *alloyName;
    int thermal;
    int compressive;
    int tensile;
    int density;
    int A;
    int B;
    int C;
};

enum {ALLOY_WAREHOUSE, COMMAND_CENTER, ALLOY_MINE};

struct facility {
    char *facilityName;
    int level;
    int id;
    int facilityType;
    void *storage;
};

// function to read file and turn it into an array of integers
FILE *openFile(char *fileName);

// function to turn file into an array of integers
int *readFile(FILE *fp, const int dataPoints);

// close file
FILE *closeFile(FILE *fp);

// print alloy stats
void printAlloy(struct alloy *alloyList, char *alloyName, int listSize);

// find bonus from harmonic factors
int bonus(int A, int B);

// find the smallest of the bonuses from harmonic factors
int minBonus(int A, int B, int C);

// display menu with available commands
int displayMenu(int sol);

// Read single line of input from user
void getCommand(char *buffer, int maxLength);

// print all of the facilities that the player has
void printFacilities(struct facility *facilityList, int facilityNum);

// display the facility's information
void printInventory(struct facility *facilityList, int facilityNum, char *facilityName);

// display all saved alloys
void printAlloys(struct alloy *alloyList, int listSize);

// display all commands
void displayCommands();