#include "ResidentialBuilding.h"
#include <iostream>

using namespace std;



ResidentialBuilding::ResidentialBuilding(int posX, int posY, ResidentialType t, int lvl)
    : Building(posX, posY, lvl), rType(t)
{
}


ResidentialBuilding::ResidentialBuilding(int posX, int posY, ResidentialType t)
    : ResidentialBuilding(posX, posY, t, 1)
{
}


ResidentialType ResidentialBuilding::getType() const {
    return rType;
}


void ResidentialBuilding::displayInformations() const {
    Building::displayInformations();

    cout << "   - Classe : ResidentialBuilding" << endl;
    cout << "   - Type : ";
    switch (rType) {
        case HOUSE:
            cout << "House";
            break;
        default:
            cout << "Inconnu";
            break;
    }
    cout << endl;
}
