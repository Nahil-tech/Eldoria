#include <type_traits>

using namespace std;


template <typename T>
int Village::getNumberBuildingType() const {
    static_assert(std::is_base_of<Building, T>::value,
                "T must inherit from Building");
    
    int number = 0;

    for (const auto& b : buildings) {
        if (dynamic_cast<const T*>(b.get()) != nullptr) {
            ++number;
        }
    }

    return number;
}


template <typename T>
T* Village::addBuildingType(const T& building) {
    static_assert(std::is_base_of<Building, T>::value,
                  "T must inherit from Building");

    auto ptr = make_unique<T>(building);
    T* rawPtr = ptr.get();
    buildings.push_back(move(ptr));
    return rawPtr;
}


template <typename T>
vector<const T*> Village::getBuildingsTypeList() const {
    static_assert(std::is_base_of<Building, T>::value,
                "T must inherit from Building");
    
    vector<const T*> buildingsList;

    for (const auto& b: buildings) {
        auto castedBuilding = dynamic_cast<const T*>(b.get());
        if (castedBuilding != nullptr) {
            buildingsList.push_back(castedBuilding);
        }     
    }

    return buildingsList;
}


