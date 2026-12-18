#ifndef JUDAH_FILE_H
#define JUDAH_FILE_H

#include <stdio.h>
#include "judahAlloy.h"
#include "judahFacility.h"

struct saveData {
    int sol;
    int alloyAmount;
    struct alloy *alloys;
    int facilityAmount;
    struct facility *facilities;
};

// function to read file and turn it into an array of integers
FILE *openFile(const char *fileName);

// close file
FILE *closeFile(FILE *fp);

// get the current sol 
int getSol(FILE *fp);

// get all of the saved alloys
struct alloy *getAlloys(FILE *fp, int *alloyNumPtr);

// get all of the saved facilities
struct facility *getFacilities(FILE *fp, int *facilityNum, struct alloy *alloyList, int alloyAmount);

// read entire save file
struct saveData readFile(const char *fileName);

// create a new save file
FILE *createFile(const char *fileName);

#endif