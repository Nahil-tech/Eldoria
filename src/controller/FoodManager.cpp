#include "FoodManager.h"
#include "FoodType.h"
#include <iostream>

using namespace std;

FoodManager::FoodManager(PopulationManager* pm, const RessourceManager* rm, const Village* v) {
    if (pm == nullptr) throw invalid_argument("pm cannot be nullptr");
    if (rm == nullptr) throw invalid_argument("rm cannot be nullptr");
    if (v  == nullptr) throw invalid_argument("v cannot be nullptr");

    populationManager = pm;
    ressourceManager  = rm;
    village           = v;

    foods[CORN] = 50.f;
    totalFood   = 50.f;
}

void FoodManager::updateFood(float deltaTime, float foodMultiplier) {
    totalPopulation = populationManager->getTotalPopulationNumber();

    // --- Production des fermes actives ---
    vector<const ProductionBuilding*> pBuildings = village->getProductionBuildings();
    for (const ProductionBuilding* b : pBuildings) {
        if (b->isUnderConstruction() || !b->isValid())
            continue;

        float rate = b->getProduction();
        switch (b->getType()) {
            case FARM:
                foods[CORN] += rate * deltaTime * foodMultiplier;
                break;
            default:
                break;
        }
    }

    if (foodMultiplier != 1.0f) {
        cout << "[ETE] Bonus de production alimentaire x" << foodMultiplier
             << " applique aux fermes." << endl;
    }

    // --- Consommation par la population ---
    float consumption = static_cast<float>(totalPopulation) * deltaTime;
    foods[CORN] -= consumption;

    // --- Recalcul du total ---
    totalFood = 0.f;
    for (const auto& [type, amount] : foods) {
        totalFood += amount;
    }

    // --- Gestion de la famine ---
    if (totalFood < 0.f) {
        int jobless = populationManager->getJoblessNumber();
        int workers = populationManager->getWorkersNumber();

        if (jobless > 0) {
            populationManager->removeJobless(1);
        } else if (workers > 0) {
            populationManager->removeWorker(1);
            populationManager->removeJobless(1);
        }
        foods[CORN] = 0.f;
        totalFood   = 0.f;

        cout << "[FAMINE] Manque de nourriture ! Un habitant est mort de faim." << endl;
    }
}

int FoodManager::getTotalFood() const {
    return totalFood;
}

void FoodManager::displayInformations() const {
    cout << "--- Nourriture ---" << endl;
    cout << "  Total : " << totalFood << endl;
    cout << "  Types :" << endl;
    cout << "    - CORN : " << foods.at(CORN) << endl;
    cout << "------------------" << endl;
}