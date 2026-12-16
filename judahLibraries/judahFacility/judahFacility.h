#define LEVEL_1_STORAGE 5

enum {ALLOY_WAREHOUSE, COMMAND_CENTER, ALLOY_MINE};

struct facility {
    char *facilityName;
    int level;
    int id;
    int facilityType;
    void *storage;
};

// print all of the facilities that the player has
void printFacilities(struct facility *facilityList, int facilityNum);

// display the facility's information
void printInventory(struct facility *facilityList, int facilityNum, char *facilityName);