#include "buildingTargets.h"

const struct build WAREHOUSE_BLUEPRINT = {
    .buildingType = ALLOY_WAREHOUSE,
    .thermalWeight = 0.05,
    .compressiveWeight = 0.1,
    .tensileWeight = 0.05,
    .densityWeight = 0.05,
    .thermalTarget = 20,
    .compressiveTarget = 50,
    .tensileTarget = 20,
    .densityTarget = 30,
    .defaultMaterial = 10.0
};

const struct build MINE_BLUEPRINT = {
    .buildingType = ALLOY_MINE,
    .thermalWeight = 0.1,
    .compressiveWeight = 0.05,
    .tensileWeight = 0.1,
    .densityWeight = 0.05,
    .thermalTarget = 40,
    .compressiveTarget = 30,
    .tensileTarget = 50,
    .densityTarget = 20,
    .defaultMaterial = 15.0
};