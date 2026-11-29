#include "ProductionBuilding.h"

using namespace std;


int ProductionBuilding::validateWorkerCost(int worker) {
    if (worker <= 0)
        throw invalid_argument("worker must be > 0");
    return worker;
}


int ProductionBuilding::validateProduction(int production) {
    if (production < 0)
        throw invalid_argument("baseProduction must be >= 0");
    return production;
}


ProductionBuilding::ProductionBuilding(int posX, int posY, ProductionType t, int lvl)
    : Building(posX, posY, lvl), pType(t)
{
    switch (pType) {
        case FARM:
            workerCost = 2;
            baseProduction = 3;
            productedResource = FOOD;
            break;

        case MINE:
            workerCost = 5;
            baseProduction = 2;
            productedResource = STONE;
            break;

        case LUMBERMILL:
            workerCost = 3;
            baseProduction = 2;
            productedResource = WOOD;
            break;
    }
}


ProductionBuilding::ProductionBuilding(int posX, int posY, ProductionType t)
    : ProductionBuilding(posX, posY, t, 1)
{
}


int ProductionBuilding::getWorkerCost() const {
    return workerCost;
}


int ProductionBuilding::getProduction() const {
    return baseProduction * level;
}


int ProductionBuilding::getBaseProduction() const {
    return baseProduction;
}


ProductionType ProductionBuilding::getType() const {
    return pType;
}


RessourceType ProductionBuilding::getProducedResource() const {
    return productedResource;
}


void ProductionBuilding::displayInformations() const {
    Building::displayInformations(); 
    cout << "   - Classe : ProductionBuilding" << endl;
    cout << "   - Type : ";
    switch (pType) {
        case FARM:
            cout << "Farm";
            break;
        case MINE:
            cout << "Mine";
            break;
        case LUMBERMILL:
            cout << "LUMBERMILL";
            break;
        default:
            cout << "Inconnu";
            break;
    }
    cout << endl;
    cout << "   - WorkerCost : " << workerCost << endl;
    cout << "   - baseProduction : " << baseProduction << endl;
}


void ProductionBuilding::testRegressions() {
    cout << "=== Test de régression de ProductionBuilding ===" << endl;

    // Test des constructeurs
    ProductionBuilding farm(0, 0, FARM, 2);
    assert(farm.getLevel() == 2);
    assert(farm.getType() == FARM);
    assert(farm.getProducedResource() == FOOD);
    assert(farm.getWorkerCost() == 2);
    assert(farm.getBaseProduction() == 3);
    assert(farm.getProduction() == 3 * 2); // baseProduction * level

    ProductionBuilding mine(1, 1, MINE);
    assert(mine.getLevel() == 1);
    assert(mine.getType() == MINE);
    assert(mine.getProducedResource() == STONE);
    assert(mine.getWorkerCost() == 5);
    assert(mine.getBaseProduction() == 2);
    assert(mine.getProduction() == 2 * 1);

    ProductionBuilding lumbermill(2, 3, LUMBERMILL, 5);
    assert(lumbermill.getLevel() == 5);
    assert(lumbermill.getType() == LUMBERMILL);
    assert(lumbermill.getProducedResource() == WOOD);
    assert(lumbermill.getWorkerCost() == 3);
    assert(lumbermill.getBaseProduction() == 2);
    assert(lumbermill.getProduction() == 2 * 5);

    cout << "   - constructeurs et getters passés avec succès !" << endl;

    // Test upgrade (hérité de Building)
    int prevLevel = mine.getLevel();
    mine.upgrade();
    assert(mine.getLevel() == prevLevel + 1);
    assert(mine.getProduction() == mine.getBaseProduction() * mine.getLevel());

    cout << "   - upgrade() et getProduction() passés avec succès !" << endl;

    // Test displayInformations (test visuel)
    cout << "   - affichage informations (test visuel) :" << endl;
    farm.displayInformations();
    mine.displayInformations();
    lumbermill.displayInformations();

    cout << "=== Tous les tests de ProductionBuilding réussis ===" << endl;
}
