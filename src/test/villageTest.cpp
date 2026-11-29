#include "Village.h"
#include "ProductionBuilding.h"
#include "ResidentialBuilding.h"
#include <cassert>
#include <iostream>

using namespace std;


int main() {
    Village village;

    village.addBuilding(make_unique<ProductionBuilding>(1, 1, MINE, 1));
    village.addBuilding(make_unique<ResidentialBuilding>(2, 3, HOUSE, 2));
    village.addBuilding(ResidentialBuilding(7, 8, HOUSE, 99));
    village.addBuilding(ProductionBuilding(1, 4, FARM, 99));

    // ===== TESTS LISTES =====
    {
        auto prodList = village.getProductionBuildings();
        auto resList = village.getResidentialBuildings();

        // Vérifie les tailles
        assert(prodList.size() == 2);
        assert(resList.size() == 2);

        // Vérifie les types dynamiques
        for (const auto* b : prodList) {
            assert(dynamic_cast<const ProductionBuilding*>(b) != nullptr);
        }

        for (const auto* b : resList) {
            assert(dynamic_cast<const ResidentialBuilding*>(b) != nullptr);
        }
    }

    village.displayInformations();

    // ===== SUPPRESSIONS =====
    ProductionBuilding* b = dynamic_cast<ProductionBuilding*>(village[0]);
    village.removeBuilding(b);
    village.removeBuilding(0);

    // ===== TESTS APRÈS SUPPRESSION =====
    {
        auto prodList = village.getProductionBuildings();
        auto resList = village.getResidentialBuildings();

        assert(village.size() == 2);

        // Après suppression :
        // - 1 production
        // - 1 residential
        assert(prodList.size() == 1);
        assert(resList.size() == 1);

        // Vérifie cohérence avec les compteurs
        assert(village.getNumberProductionBuilding() == 1);
        assert(village.getNumberResidentialBuilding() == 1);
    }

    cout << "--- AFTER REMOVAL ---" << endl;
    cout << "Village contient : " << village.size() << " batiments" << endl;
    cout << "Nombre de batiments type PRODUCTION : ";
    cout << village.getNumberProductionBuilding() << endl;
    cout << "Nombre de batiments type RESIDENTIAL : ";
    cout << village.getNumberResidentialBuilding() << endl;

    cout << "All tests passed!" << endl;

    return 0;
}