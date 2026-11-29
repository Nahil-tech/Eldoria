#include <iostream>
#include "RessourceManager.h"

using namespace std;


int main() {
    Village village;

    village.addBuilding(make_unique<ProductionBuilding>(1, 1, MINE, 1));
    village.addBuilding(make_unique<ResidentialBuilding>(8, 99, HOUSE, 2));
    village.addBuilding(ResidentialBuilding(1, 1, HOUSE, 99));
    village.addBuilding(ProductionBuilding(8, 7, FARM, 3));

    RessourceManager manager(village);
    cout << manager.getTotalProductionForResource(FOOD) << endl;
    return 0;
}