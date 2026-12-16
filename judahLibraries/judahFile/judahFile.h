#include <stdio.h>

// function to read file and turn it into an array of integers
FILE *openFile(char *fileName);

// function to turn file into an array of integers
void readFile(FILE *fp, int *saveSol, int *saveFacilityNum, struct facility *facilityList, struct alloy *alloyList);

// close file
FILE *closeFile(FILE *fp);