#include "Village.h"
#include <algorithm>
#include <iostream>

using namespace std;


Building* Village::operator[](size_t i) {
    if (i >= buildings.size()) {
        throw out_of_range("index i out of range");
    }
    return buildings[i].get();
}


const Building* Village::operator[](size_t i) const {
    if (i >= buildings.size()) {
        throw out_of_range("index i out of range");
    }
    return buildings[i].get();
}


size_t Village::size() const {
    return buildings.size();
}


void Village::addBuilding(unique_ptr<Building> building) {
    if (!building) {
        throw invalid_argument("building cannot be nullptr");
    }
    buildings.push_back(move(building));
}


ResidentialBuilding* Village::addBuilding(const ResidentialBuilding& building) {
    return addBuildingType<ResidentialBuilding>(building);
}


ProductionBuilding* Village::addBuilding(const ProductionBuilding& building) {
    return addBuildingType<ProductionBuilding>(building);
}


void Village::removeBuilding(Building* building) {
    if (!building) {
        throw invalid_argument("building cannot be nullptr");
    }
    
    auto it = find_if(
        buildings.begin(), buildings.end(),
        [building](const unique_ptr<Building>& b) {
            return b.get() == building;
        }
    );

    if (it != buildings.end()) {
        buildings.erase(it);
    }
    else {
        throw invalid_argument("building not found in village");
    }
}


void Village::removeBuilding(int i) {
    if (i < 0 || static_cast<size_t>(i) >= buildings.size()) {
        throw out_of_range("index i out of range");
    }
    buildings.erase(buildings.begin() + i);
}


void Village::displayInformations() const {
    cout << "--- Village ---" << endl;
    cout << "  Nombre batiments : " << buildings.size() << endl;

    if (buildings.size() != 0) {
        cout << "  Liste batiments :" << endl; 
        for (const auto& b : buildings) {
            cout << "- ";
            b->displayInformations();
        }
    }

    cout << "---------------" << endl;
}


int Village::getNumberResidentialBuilding() const {
    return getNumberBuildingType<ResidentialBuilding>();
}


int Village::getNumberProductionBuilding() const {
    return getNumberBuildingType<ProductionBuilding>();
}


vector<const ProductionBuilding*> Village::getProductionBuildings() const {
    return getBuildingsTypeList<ProductionBuilding>();
}


vector<const ResidentialBuilding*> Village::getResidentialBuildings() const {
    return getBuildingsTypeList<ResidentialBuilding>();
}