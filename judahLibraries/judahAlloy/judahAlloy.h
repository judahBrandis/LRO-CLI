#ifndef JUDAH_ALLOY_H
#define JUDAH_ALLOY_H

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "judahFacility.h"

// maximum harmonic factor bonus
#define MAX_BONUS 20
// maximum length of alloy's name
#define MAX_ALLOY_NAME 60

struct alloy {
    char alloyName[MAX_ALLOY_NAME];
    int thermal;
    int compressive;
    int tensile;
    int density;
    int A;
    int B;
    int C;
};

// print alloy stats
void printAlloy(struct alloy *alloyList, char *alloyName, int listSize);

// find bonus from harmonic factors
int bonus(int A, int B);

// find the smallest of the bonuses from harmonic factors
int minBonus(int A, int B, int C);

// display all saved alloys
void printAlloys(struct alloy *alloyList, int listSize);

// add a new alloy to the alloy list
void addAlloy(struct saveData *myData, struct alloy *newAlloy);

#endif