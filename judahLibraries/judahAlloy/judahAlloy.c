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
void printAlloys(struct alloy *alloyList, int listSize) {
    printf("Alloy Name           | THR | COS | TES | DE  | Quantity (Coming soon)");
    printf("\n%-20s | %-3d | ", alloyList->alloyName, alloyList->thermal + bonus(alloyList->A, alloyList->B));
    printf("%-3d | %-3d | %-3d | N/A", alloyList->compressive + bonus(alloyList->B, alloyList->C), alloyList->tensile + bonus(alloyList->A, alloyList->C), alloyList->density + minBonus(alloyList->A, alloyList->B, alloyList->C));
    for (int i = 1; i < listSize; i++) {
        printf("\n%-20s | %-3d | ", (alloyList+i)->alloyName, (alloyList+i)->thermal + bonus((alloyList+i)->A, (alloyList+i)->B));
        printf("%-3d | %-3d | %-3d | N/A", (alloyList+i)->compressive + bonus((alloyList+i)->B, (alloyList+i)->C), (alloyList+i)->tensile + bonus((alloyList+i)->A, (alloyList+i)->C), (alloyList+i)->density + minBonus((alloyList+i)->A, (alloyList+i)->B, (alloyList+i)->C));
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