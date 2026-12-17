#include <stdio.h>
#include <stdlib.h>
#include "judahFile.h"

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

// close file
FILE *closeFile(FILE *fp) {
    fclose(fp);
    fp = NULL;
    return fp;
}

// get the current sol 
int getSol(FILE *fp) {
    int sol;

    // rewind file to begin and read first line for sol
    rewind(fp);
    fscanf(fp, "Sol: %d", &sol);

    return sol;
}

// get all of the saved alloys
struct alloy *getAlloys(FILE *fp, int *alloyNumPtr) {
    // get number of alloys and allocate space for alloy list
    fscanf(fp, " Alloy Quantity: %d", alloyNumPtr);
    struct alloy *alloyList = malloc(*alloyNumPtr * sizeof(struct alloy));

    // copy alloy info for each alloy in list
    for (int i = 0; i < *alloyNumPtr; i++) {
        // copy alloy properties
        fscanf(fp, " Alloy Name: %[^\n]", alloyList[i].alloyName);
        fscanf(fp, " Thermal: %d", &(alloyList+i)->thermal);
        fscanf(fp, " Compressive: %d", &(alloyList+i)->compressive);
        fscanf(fp, " Tensile: %d", &(alloyList+i)->tensile);
        fscanf(fp, " Density: %d", &(alloyList+i)->density);
        fscanf(fp, " HF-A: %d", &(alloyList+i)->A);
        fscanf(fp, " HF-B: %d", &(alloyList+i)->B);
        fscanf(fp, " HF-C: %d", &(alloyList+i)->C);
    }

    return alloyList;
}

// get all of the saved facilities
struct facility *getFacilities(FILE *fp, int *facilityNum, struct alloy *alloyList, int alloyAmount) {
    // get number of facilities and allocate space for facility list
    fscanf(fp, " Facility Quantity: %d", facilityNum);
    struct facility *facilityList = malloc(*facilityNum * sizeof(struct facility));

    for (int i = 0; i < *facilityNum; i++) {
        facilityList[i].storage = NULL;
        fscanf(fp, " Facility Name: %[^\n]", facilityList[i].facilityName);
        fscanf(fp, " Level: %d", &(facilityList+i)->level);
        fscanf(fp, " ID: %d", &(facilityList+i)->id);
        fscanf(fp, " Type: %d", &(facilityList+i)->facilityType);

        if ((facilityList+i)->facilityType == ALLOY_WAREHOUSE) {
            int storageSize = ((facilityList+i)->level > 1) ? LEVEL_2_STORAGE : LEVEL_1_STORAGE;
            struct alloy *inventory = malloc(storageSize * sizeof(struct alloy));
            for (int j = 0; j < storageSize; j++) {
                char alloyName[MAX_ALLOY_NAME];
                fscanf(fp, " Alloy Name: %[^\n]", alloyName);
                if (strcmp(alloyName, "N/A") == 0) {
                    strcpy(inventory[j].alloyName, "N/A");
                    inventory[j].thermal = 0;
                    inventory[j].compressive = 0;
                    inventory[j].tensile = 0;
                    inventory[j].density = 0;
                    inventory[j].A = 0;
                    inventory[j].B = 0;
                    inventory[j].C = 0;
                }
                else
                    // find alloy from alloy list and put it in storage
                    for (int k = 0; k < alloyAmount; k++) {
                        // once alloy match is found, copy it over to the current storage
                        if (strcmp((alloyList+k)->alloyName, alloyName) == 0) {
                            inventory[j] = alloyList[k];
                            break;
                        }
                    }
            }
            (facilityList+i)->storage = inventory;
        }
        if ((facilityList+i)->facilityType == ALLOY_MINE) {
            char mineAlloyName[MAX_ALLOY_NAME];
            fscanf(fp, " Alloy: %[^\n]", mineAlloyName);

            for (int j = 0; j < alloyAmount; j++) 
                if (strcmp(mineAlloyName, (alloyList+j)->alloyName) == 0) {
                    (facilityList+i)->storage = (alloyList+j);
                    break;
                }
        }
    }
    return facilityList;
}

// read entire save file
struct saveData readFile(char *fileName) {
    struct saveData newData;
    FILE *fp = openFile(fileName);

    newData.sol = getSol(fp);
    newData.alloys = getAlloys(fp, &newData.alloyAmount);
    newData.facilities = getFacilities(fp, &newData.facilityAmount, newData.alloys, newData.alloyAmount);

    fp = closeFile(fp);
    return newData;
}