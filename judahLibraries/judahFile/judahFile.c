#include <stdio.h>
#include <stdlib.h>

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
void readFile(FILE *fp, int *saveSol, int *saveFacilityNum, struct facility *facilityList, struct alloy *alloyList) {
    
}

// close file
FILE *closeFile(FILE *fp) {
    fclose(fp);
    fp = NULL;
    return fp;
}