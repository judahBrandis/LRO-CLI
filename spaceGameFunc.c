#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "spaceGame.h"

const int MAX_BONUS = 20;

// function to read file and turn it into an array of integers
FILE *openFile(char *fileName) {
    // open file in read mode
    FILE *fp = fopen(fileName, "r");

    // if file doesn't exist then print DEBUG and exit program
    if (fp == NULL) {
        printf("\n\nERROR: FILE COULD NOT BE FOUND");
        exit(EXIT_FAILURE);
    }

    return fp;
}

// function to turn file into an array of integers
int *readFile(FILE *fp, const int DATA_POINTS) {
    int *myData = malloc(DATA_POINTS * sizeof(int));
    for (int i = 0; i < DATA_POINTS; i++) 
        fscanf(fp, "%d", myData + i);

    return myData;
}

// close file
FILE *closeFile(FILE *fp) {
    fclose(fp);
    fp = NULL;
    return fp;
}

// print alloy stats
void printAlloy(struct alloy *alloyList, char *alloyName, int listSize) {
    struct alloy myAlloy;
    for (int j = 0; j < listSize; j++) {
        if (strcmp((alloyList+j)->alloyName, alloyName) == 0) {
            myAlloy = *(alloyList + j);
            printf("Material Name:             | ");
            for (int i = 0; myAlloy.alloyName[i] != '\0'; i++)
                printf("%c", myAlloy.alloyName[i]);
            printf("\nThermal Resistance (THR)   | %d (+%d)",myAlloy.thermal, bonus(myAlloy.A, myAlloy.B));
            printf("\nCompressive Strength (COS) | %d (+%d)",myAlloy.compressive, bonus(myAlloy.B, myAlloy.C));
            printf("\nTensile Strength (TES)     | %d (+%d)",myAlloy.tensile, bonus(myAlloy.C, myAlloy.A));
            printf("\nDensity (DE)               | %d (+%d)",myAlloy.density, minBonus(myAlloy.A, myAlloy.B, myAlloy.C));
            printf("\nHF-A                       | %d",myAlloy.A);
            printf("\nHF-B                       | %d",myAlloy.B);
            printf("\nHF-C                       | %d",myAlloy.C);
            return;
        }
    }
    printf("ALLOY HAS NOT BEEN RECORDED");
    return;
}

// find bonus from harmonic factors
int bonus(int A, int B) {
    return MAX_BONUS / (1 + sqrt(abs(A - B)));
}

// find the smallest of the bonuses from harmonic factors
int minBonus(int A, int B, int C) {
    int min = bonus(A, B);
    if (bonus(B, C) < min)
        min = bonus(B, C);
    if (bonus(C, A) < min)
        min = bonus(C, A);
    
    return min;
}

// Read single line of input from user
void getCommand(char *buffer, int maxLength) {
    printf("\n> ");
    if (fgets(buffer, maxLength, stdin) != NULL) {
        // Remove the trailing newline '\n' that fgets keeps
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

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

// display all saved alloys
void printAlloys(struct alloy *alloyList, int listSize) {
    printf("Alloy Name           | THR | COS | TES | DE  | Quantity (Coming soon)");
    printf("\n%-20s | %-3d | ", alloyList->alloyName, alloyList->thermal + bonus(alloyList->A, alloyList->B));
    printf("%-3d | %-3d | %-3d | N/A", alloyList->compressive + bonus(alloyList->B, alloyList->C), alloyList->tensile + bonus(alloyList->A, alloyList->C), alloyList->density + minBonus(alloyList->A, alloyList->B, alloyList->C));
    for (int i = 1; i < listSize; i++) {
        printf("\n%-20s | %-3d | ", (alloyList+i)->alloyName, (alloyList+i)->thermal + bonus((alloyList+i)->A, (alloyList+i)->B));
        printf("%-3d | %-3d | %-3d | N/A", (alloyList+i)->compressive + bonus((alloyList+i)->B, (alloyList+i)->C), (alloyList+i)->tensile + bonus((alloyList+i)->A, (alloyList+i)->C), (alloyList+i)->density + minBonus((alloyList+i)->A, (alloyList+i)->B, (alloyList+i)->C));
    }
}

// display all commands
void displayCommands() {
    printf("exit: Save and stop the application\n");
    printf("alloy list: Display all saved alloys\n");
    printf("facility list: Display all facilities\n");
    printf("print alloy [alloy name]: Display all properties of a specific alloy\n");
    printf("inventory [facility name]: Display all of the alloys in an alloy warehouse\n");
    printf("help: Display all available commands");
    return;
}