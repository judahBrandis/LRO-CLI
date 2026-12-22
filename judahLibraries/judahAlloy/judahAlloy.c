#include "judahAlloy.h"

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

// display all saved alloys
void printAlloys(struct alloy *alloyList, int listSize, struct saveData myData) {
    printf("Alloy Name           | THR | COS | TES | DE  | Quantity");
    printf("\n%-20s | %-3d | ", alloyList->alloyName, alloyList->thermal + bonus(alloyList->A, alloyList->B));
    printf("%-3d | %-3d | %-3d | %-d", alloyList->compressive + bonus(alloyList->B, alloyList->C), alloyList->tensile + bonus(alloyList->A, alloyList->C), alloyList->density + minBonus(alloyList->A, alloyList->B, alloyList->C), quantityAlloy(myData, *alloyList));
    for (int i = 1; i < listSize; i++) {
        printf("\n%-20s | %-3d | ", (alloyList+i)->alloyName, (alloyList+i)->thermal + bonus((alloyList+i)->A, (alloyList+i)->B));
        printf("%-3d | %-3d | %-3d | %-d", (alloyList+i)->compressive + bonus((alloyList+i)->B, (alloyList+i)->C), (alloyList+i)->tensile + bonus((alloyList+i)->A, (alloyList+i)->C), (alloyList+i)->density + minBonus((alloyList+i)->A, (alloyList+i)->B, (alloyList+i)->C), quantityAlloy(myData, *(alloyList+i)));
    }
}

// add a new alloy to the alloy list
void addAlloy(struct saveData *insertData, struct alloy *newAlloy) {
    // copy over values from pointer to a nonpointer representation
    struct saveData myData;
    myData.sol = insertData->sol;
    myData.alloyAmount = insertData->alloyAmount;
    myData.alloys = insertData->alloys;
    myData.facilityAmount = insertData->facilityAmount;
    myData.facilities = insertData->facilities;
    
    // create temporary alloy list to store all of the alloys
    struct alloy *alloyList = myData.alloys;
    struct alloy *tempAlloyList = malloc(myData.alloyAmount * sizeof(struct alloy));
    for (int i = 0; i < myData.alloyAmount; i++) {
        strcpy((tempAlloyList+i)->alloyName, (alloyList+i)->alloyName);
        (tempAlloyList+i)->thermal = (alloyList+i)->thermal;
        (tempAlloyList+i)->compressive = (alloyList+i)->compressive;
        (tempAlloyList+i)->tensile = (alloyList+i)->tensile;
        (tempAlloyList+i)->density = (alloyList+i)->density;
        (tempAlloyList+i)->A = (alloyList+i)->A;
        (tempAlloyList+i)->B = (alloyList+i)->B;
        (tempAlloyList+i)->C = (alloyList+i)->C;
    }

    // allocate more memory for alloy list and copy alloy data back
    free(alloyList);
    alloyList = malloc((1 + myData.alloyAmount) * sizeof(struct alloy));
    for (int i = 0; i < myData.alloyAmount; i++) {
        strcpy((alloyList+i)->alloyName, (tempAlloyList+i)->alloyName);
        (alloyList+i)->thermal = (tempAlloyList+i)->thermal;
        (alloyList+i)->compressive = (tempAlloyList+i)->compressive;
        (alloyList+i)->tensile = (tempAlloyList+i)->tensile;
        (alloyList+i)->density = (tempAlloyList+i)->density;
        (alloyList+i)->A = (tempAlloyList+i)->A;
        (alloyList+i)->B = (tempAlloyList+i)->B;
        (alloyList+i)->C = (tempAlloyList+i)->C;
    }
    free(tempAlloyList);

    // place new alloy info into alloy list
    strcpy((alloyList+myData.alloyAmount)->alloyName, newAlloy->alloyName);
    (alloyList+myData.alloyAmount)->thermal = newAlloy->thermal;
    (alloyList+myData.alloyAmount)->compressive = newAlloy->compressive;
    (alloyList+myData.alloyAmount)->tensile = newAlloy->tensile;
    (alloyList+myData.alloyAmount)->density = newAlloy->density;
    (alloyList+myData.alloyAmount)->A = newAlloy->A;
    (alloyList+myData.alloyAmount)->B = newAlloy->B;
    (alloyList+myData.alloyAmount)->C = newAlloy->C;

    // return the pointer so that pass by pointer
    insertData->alloys = alloyList;
    insertData->alloyAmount++;
    return;
}

// renames an alloy in both alloy list and wherever it appears in inventory
struct saveData renameAlloy(struct saveData myData, char *oldAlloyName, char *newAlloyName) {
    struct alloy *alloyList = myData.alloys;
    // make sure that the old alloy name is actually in the alloy list
    int alloyIndex = -1;
    for (int i = 0; i < myData.alloyAmount; i++) {
        if (strcmp((alloyList+i)->alloyName, oldAlloyName) == 0) {
            alloyIndex = i;
            break;
        }
    }
    if (alloyIndex == -1) {
        printf("%s cannot be found\n", oldAlloyName);
        return myData;
    }

    // replace alloy name in alloy list
    strcpy((alloyList+alloyIndex)->alloyName, newAlloyName);

    // replace alloy name in inventory
    int warehouseNum;
    struct facility *warehouseList = alloyWareHouses(myData, &warehouseNum);
    // look at each warehouse
    for (int i = 0; i < warehouseNum; i++) {
        // look through each alloy in the warehouse's inventory
        struct alloy *currentAlloys = (warehouseList+i)->storage;
        int inventorySize = ((warehouseList+i)->level == 1) ? LEVEL_1_STORAGE : LEVEL_2_STORAGE;
        for (int j = 0; j < inventorySize; j++) {
            if (strcmp((currentAlloys+j)->alloyName, oldAlloyName) == 0)
                strcpy((currentAlloys+j)->alloyName, newAlloyName);
        }
    }

    // replace alloy in mine
    int mineNum;
    struct facility *mineList = alloyMines(myData, &mineNum);
    for (int i = 0; i < mineNum; i++) {
        struct alloy *mineAlloy = (mineList + i)->storage;
        if (strcmp(mineAlloy->alloyName, oldAlloyName) == 0) {
            strcpy(mineAlloy->alloyName, newAlloyName);
        }
    }

    free(warehouseList);
    free(mineList);
    // return new data
    return myData;
}

// combine two alloys into a new one (if the alloy hasn't already been logged)
struct saveData combineAlloys(struct saveData myData, char *alloy1, char *alloy2, int amountAlloy1, int amountAlloy2) {
    // make sure that both alloys aren't the same
    if (strcmp(alloy1, alloy2) == 0) {
        printf("Cannot combine two of the same alloy");
        return myData;
    }
    
    // make sure that alloy 1 exists
    struct alloy *alloyList = myData.alloys;
    int alloyFound = 0;
    int alloy1Index;
    for (int i = 0; i < myData.alloyAmount; i++) {
        if (strcmp((alloyList+i)->alloyName, alloy1) == 0) {
            alloyFound = 1;
            alloy1Index = i;
            break;
        }
    }
    if (alloyFound == 0) {
        printf("%s could not be found", alloy1);
        return myData;
    }

    // make sure that alloy 2 exists
    alloyFound = 0;
    int alloy2Index;
    for (int i = 0; i < myData.alloyAmount; i++) {
        if (strcmp((alloyList+i)->alloyName, alloy2) == 0) {
            alloyFound = 1;
            alloy2Index = i;
            break;
        }
    }
    if (alloyFound == 0) {
        printf("%s could not be found", alloy2);
        return myData;
    }

    // ensure that the specified amount of alloy 1 is in inventory
    int alloy1Found = quantityAlloy(myData, *(alloyList+alloy1Index));
    if (alloy1Found < amountAlloy1) {
        printf("Insufficient %s for combination", alloy1);
        return myData;
    }

    // ensure that the specified amount of alloy 2 is in inventory
    int alloy2Found = quantityAlloy(myData, *(alloyList+alloy2Index));
    if (alloy2Found < amountAlloy2) {
        printf("Insufficient %s for combination", alloy2);
        return myData;
    }

    // create a new alloy that is a mixture of both alloys
    struct alloy newAlloy;

    int thermalAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        thermalAverage += (alloyList+alloy1Index)->thermal;
    for (int i = 0; i < amountAlloy2; i++) 
        thermalAverage += (alloyList+alloy2Index)->thermal;
    thermalAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.thermal = thermalAverage;

    int compressiveAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        compressiveAverage += (alloyList+alloy1Index)->compressive;
    for (int i = 0; i < amountAlloy2; i++) 
        compressiveAverage += (alloyList+alloy2Index)->compressive;
    compressiveAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.compressive = compressiveAverage;
    
    int tensileAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        tensileAverage += (alloyList+alloy1Index)->tensile;
    for (int i = 0; i < amountAlloy2; i++) 
        tensileAverage += (alloyList+alloy2Index)->tensile;
    tensileAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.tensile = tensileAverage;

    int densityAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        densityAverage += (alloyList+alloy1Index)->density;
    for (int i = 0; i < amountAlloy2; i++) 
        densityAverage += (alloyList+alloy2Index)->density;
    densityAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.density = densityAverage;

    int aAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        aAverage += (alloyList+alloy1Index)->A;
    for (int i = 0; i < amountAlloy2; i++) 
        aAverage += (alloyList+alloy2Index)->A;
    aAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.A = aAverage;

    int bAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        bAverage += (alloyList+alloy1Index)->B;
    for (int i = 0; i < amountAlloy2; i++) 
        bAverage += (alloyList+alloy2Index)->B;
    bAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.B = bAverage;

    int cAverage = 0;
    for (int i = 0; i < amountAlloy1; i++) 
        cAverage += (alloyList+alloy1Index)->C;
    for (int i = 0; i < amountAlloy2; i++) 
        cAverage += (alloyList+alloy2Index)->C;
    cAverage /= (amountAlloy1 + amountAlloy2);
    newAlloy.C = cAverage;

    // remove specified amount of each alloy from inventory
    myData = removeAlloy(myData, *(alloyList+alloy1Index), amountAlloy1);
    myData = removeAlloy(myData, *(alloyList+alloy2Index), amountAlloy2);

    // find out if any existing alloys match the properties of new alloy
    int match;
    int existingIndex;
    struct alloy existingAlloy;
    for (int i = 0; i < myData.alloyAmount; i++) {
        match = 0;
        if ((alloyList+i)->thermal == newAlloy.thermal)
            match++;
        if ((alloyList+i)->compressive == newAlloy.compressive)
            match++;
        if ((alloyList+i)->tensile == newAlloy.tensile) 
            match++;
        if ((alloyList+i)->density == newAlloy.density)
            match++;
        if ((alloyList+i)->A == newAlloy.A)
            match++;
        if ((alloyList+i)->B == newAlloy.B)
            match++;
        if ((alloyList+i)->C == newAlloy.C)
            match++;
        if (match == 7) {
            match = -1;
            existingIndex = i;
            existingAlloy = *(alloyList+i);
            break;
        }
    }

    // if matching alloy exists then insert one of that alloy into inventory
    if (match == -1) {
        for (int i = 0; i < (amountAlloy1 + amountAlloy2); i++)
            myData = placeAlloy(myData, existingAlloy);
        return myData;
    }

    // if matching alloy doesn't exist then add new alloy to alloy list and add that to inventory
    if (match != -1) {
        // give new alloy a name: Default [num]
        snprintf(newAlloy.alloyName, MAX_ALLOY_NAME, "Default %d", myData.alloyAmount);

        addAlloy(&myData, &newAlloy);
        for (int i = 0; i < (amountAlloy1 + amountAlloy2); i++)
            myData = placeAlloy(myData, newAlloy);
        return myData;
    }
}