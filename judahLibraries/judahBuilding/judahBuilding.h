#ifndef JUDAH_BUILDING_H
#define JUDAH_BUILDING_H

#include "judahAlloy.h"
#include "judahFacility.h"
#include "judahFile.h"

struct build {
    int buildingType;
    float thermalWeight;
    float compressiveWeight;
    float tensileWeight;
    float densityWeight;
    int thermalTarget;
    int compressiveTarget;
    int tensileTarget;
    int densityTarget;
    float defaultMaterial;
};

// calculate the amount of alloy needed for a building
int calculateCost(struct alloy desiredAlloy, struct build target);

// build a new thing using materials
struct saveData build(struct saveData myData, struct build newFacility, struct alloy usedAlloy);

// Propogate new facility
struct facility *addFacility(struct facility *facilityList, struct build newFacility, int facilityAmount, struct saveData *myData);

// generate a new stat 
int generateStat(int minimum, int maximum);

#endif