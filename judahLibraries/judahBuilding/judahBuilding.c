#include "judahBuilding.h"

// calculate the amount of alloy needed for a building
int calculateCost(struct alloy desiredAlloy, struct build target) {
    float thermalScore = target.thermalWeight * (float)((desiredAlloy.thermal + bonus(desiredAlloy.A, desiredAlloy.B)) - target.thermalTarget);
    float compressiveScore = target.compressiveWeight * (float)((desiredAlloy.compressive + bonus(desiredAlloy.C, desiredAlloy.B)) - target.compressiveTarget);
    float tensileScore = target.tensileWeight * (float)((desiredAlloy.tensile + bonus(desiredAlloy.A, desiredAlloy.C)) - target.tensileTarget);
    float densityScore = target.densityWeight * (float)((desiredAlloy.density + minBonus(desiredAlloy.A, desiredAlloy.B, desiredAlloy.C)) - target.densityTarget);

    float totalScore = thermalScore + compressiveScore + tensileScore + densityScore;
    int cost;

    if (totalScore <= 0) 
        cost = (int)(((-1.0 / 168.0) * totalScore * totalScore * totalScore) + target.defaultMaterial);
    else
        cost = (int)(target.defaultMaterial / (1.0 + totalScore / 10.0));

    return (cost > 0) ? cost : 1;
}

// build a new thing using materials if sufficient materials are provided
struct saveData build(struct saveData myData, struct build newFacility, struct alloy usedAlloy) {
    // determine if sufficient alloy is available
    int requiredAlloy = calculateCost(usedAlloy, newFacility);
    if (quantityAlloy(myData, usedAlloy) >= requiredAlloy) 
        myData = removeAlloy(myData, usedAlloy, requiredAlloy);
    else {
        printf("Insufficient alloy for this building");
        return myData;
    }

    struct facility *currentFacilityList = myData.facilities;

    // create a copy of current facility list
    struct facility *tempFacilityList = malloc(myData.facilityAmount * sizeof(struct facility));
    for (int i = 0; i < myData.facilityAmount; i++) {
        strcpy((tempFacilityList+i)->facilityName, (currentFacilityList+i)->facilityName);
        (tempFacilityList+i)->level = (currentFacilityList+i)->level;
        (tempFacilityList+i)->id = (currentFacilityList+i)->id;
        (tempFacilityList+i)->facilityType = (currentFacilityList+i)->facilityType;
        (tempFacilityList+i)->storage = (currentFacilityList+i)->storage;
    }

    // free current facility list, allocate more memory, and copy old facilities back to list
    free(currentFacilityList);
    currentFacilityList = malloc((1 + myData.facilityAmount) * sizeof(struct facility));
    for (int i = 0; i < myData.facilityAmount; i++) {
        strcpy((currentFacilityList+i)->facilityName, (tempFacilityList+i)->facilityName);
        (currentFacilityList+i)->level = (tempFacilityList+i)->level;
        (currentFacilityList+i)->id = (tempFacilityList+i)->id;
        (currentFacilityList+i)->facilityType = (tempFacilityList+i)->facilityType;
        (currentFacilityList+i)->storage = (tempFacilityList+i)->storage;
    }
    free (tempFacilityList);

    // insert new facility at end of facility list
    myData.facilityAmount++;
    currentFacilityList = addFacility(currentFacilityList, newFacility, myData.facilityAmount, &myData);
    
    myData.facilities = currentFacilityList;
    return myData;
}

// Propogate new facility
struct facility *addFacility(struct facility *facilityList, struct build newFacility, int facilityAmount, struct saveData *myData) {
    (facilityList+facilityAmount-1)->level = 1;
    (facilityList+facilityAmount-1)->id = facilityAmount;

    if (newFacility.buildingType == ALLOY_WAREHOUSE) {
        (facilityList+facilityAmount-1)->facilityType = ALLOY_WAREHOUSE;

        // find out how many existing alloy warehouses there are and name new warehouse accordingly
        int existingWareHouses = 0;
        for (int i = 0; i < facilityAmount; i++) 
            if ((facilityList+i)->facilityType == ALLOY_WAREHOUSE)
                existingWareHouses++;
        snprintf((facilityList+facilityAmount-1)->facilityName, sizeof((facilityList+facilityAmount-1)->facilityName), "Alloy Warehouse %d", existingWareHouses);

        // setup storage
        struct alloy *newStorage = malloc(LEVEL_1_STORAGE * sizeof(struct alloy));
        for (int i = 0; i < LEVEL_1_STORAGE; i++) 
            strcpy((newStorage+i)->alloyName, "N/A");
            // all other stats will be random values until an alloy is stored
        (facilityList+facilityAmount-1)->storage = newStorage;
    }
    if (newFacility.buildingType == ALLOY_MINE) {
        (facilityList+facilityAmount-1)->facilityType = ALLOY_MINE;

        // find out how many existing alloy mines there are and name new warehouse accordingly
        int existingMines = 0;
        for (int i = 0; i < facilityAmount; i++) 
            if ((facilityList+i)->facilityType == ALLOY_MINE)
                existingMines++;
        snprintf((facilityList+facilityAmount-1)->facilityName, sizeof((facilityList+facilityAmount-1)->facilityName), "Alloy Mine %d", existingMines);

        // generate a random alloy for the mine to generate
        struct alloy *mineAlloy = malloc(sizeof(struct alloy));
        strcpy(mineAlloy->alloyName, "Default");
        mineAlloy->thermal = generateStat(1, 100);
        mineAlloy->compressive = generateStat(1, 100);
        mineAlloy->tensile = generateStat(1, 100);
        mineAlloy->density = generateStat(1, 100);
        mineAlloy->A = generateStat(1, 100);
        mineAlloy->B = generateStat(1, 100);
        mineAlloy->C = generateStat(1, 100);
        (facilityList+facilityAmount-1)->storage = mineAlloy;
        addAlloy(myData, mineAlloy);
    }
    return facilityList;
}

// generate a new stat 
int generateStat(int minimum, int maximum) {
    return (rand() % (maximum - minimum + 1)) + minimum;
}