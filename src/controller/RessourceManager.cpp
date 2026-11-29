#include "RessourceManager.h"
#include "storageBuilding.h" // INDISPENSABLE pour lire les granges !
#include <iostream>

using namespace std;


/**
 * @brief Construit le gestionnaire, l'associe au village et initialise les stocks.
 *
 * Stocke un pointeur non-propriétaire vers le village pour pouvoir interroger
 * ses granges lors du calcul de capacité. Peuple la liste interne avec les
 * bâtiments de production déjà présents dans le village au moment de la création.
 * Les stocks de WOOD et STONE sont initialisés à 100 unités chacun.
 *
 * @param village Référence constante vers le village à surveiller.
 */
RessourceManager::RessourceManager(const Village& village) {
    villagePtr = &village;
    buildings = village.getProductionBuildings();

    ressources[STONE] = 100.f;
    ressources[WOOD]  = 100.f;
}


/**
 * @brief Enregistre un nouveau bâtiment de production.
 *
 * Les bâtiments produisant FOOD sont silencieusement ignorés : la nourriture
 * est gérée par FoodManager, pas par RessourceManager.
 *
 * @param building Pointeur non-propriétaire vers le bâtiment à enregistrer.
 * @throws std::invalid_argument si building est nullptr.
 * @throws std::invalid_argument si building produit NONE (ressource invalide).
 */
void RessourceManager::onBuildingAdded(const ProductionBuilding* building) {
    if (!building) {
        throw invalid_argument("building cannot be nullptr");
    }

    if (building->getProducedResource() == NONE) {
        throw invalid_argument("building must produce a valid resource");
    }

    if (building->getProducedResource() == FOOD) {
        return;
    }

    buildings.push_back(building);
}


/**
 * @brief Désenregistre un bâtiment de production existant.
 *
 * Recherche le pointeur dans la liste interne par comparaison d'adresse.
 * Si le bâtiment n'est pas trouvé, une exception est levée.
 *
 * @param building Pointeur vers le bâtiment à retirer.
 * @throws std::invalid_argument si building est nullptr.
 * @throws std::invalid_argument si building est introuvable dans la liste.
 */
void RessourceManager::onBuildingRemoved(const ProductionBuilding* building) {
    if (!building) {
        throw invalid_argument("building cannot be nullptr");
    }

    auto it = find(buildings.begin(), buildings.end(), building);

    if (it != buildings.end()) {
        buildings.erase(it);
    }
    else {
        throw invalid_argument("building not found in resource manager");
    }
}


/**
 * @brief Calcule la production totale par tour pour un type de ressource.
 *
 * Additionne la valeur de production de tous les bâtiments enregistrés dont
 * getProducedResource() correspond au type demandé. L'état du bâtiment
 * (construction, validité) n'est pas pris en compte ici : cette méthode
 * est destinée à l'affichage de la production théorique dans l'interface.
 *
 * @param type Type de ressource souhaité. FOOD n'est pas supporté.
 * @return Somme des productions de tous les bâtiments concernés.
 * @throws std::invalid_argument si type vaut FOOD.
 */
int RessourceManager::getTotalProductionForResource(RessourceType type) const {
    if (type == FOOD) {
        throw invalid_argument("ressourceManager does not track food production");
    }

    float total = 0.f;

    for (const ProductionBuilding* b : buildings) {
        if (b->getProducedResource() == type) {
            total += b->getProduction();
        }
    }

    return total;
}


/**
 * @brief Consomme une quantité de ressource si le stock le permet.
 *
 * Vérifie que le stock courant du type demandé est supérieur ou égal à amount
 * avant de déduire la valeur. En cas de stock insuffisant, le stock est laissé
 * intact et false est retourné.
 *
 * @param type   Type de ressource à consommer.
 * @param amount Quantité à déduire.
 * @return true si la consommation a été effectuée, false sinon.
 */
bool RessourceManager::consumeRessources(RessourceType type, float amount) {
    if (ressources[type] < amount) {
        return false;
    }
    ressources[type] -= amount;
    return true;
}


/**
 * @brief Calcule la capacité maximale de stockage en tenant compte des granges.
 *
 * La capacité de base est fixée à 150 unités. Chaque StorageBuilding présent
 * dans le village contribue à l'augmenter via getCapacityContribution().
 * Cette valeur est recalculée à chaque appel pour refléter les constructions récentes.
 *
 * @return Capacité totale en unités de ressource (base + contributions des granges).
 */
int RessourceManager::getMaxCapacity() const {
    int baseLimit = 150;
    int bonus = 0;

    auto granges = villagePtr->getBuildingsTypeList<StorageBuilding>();

    for (const auto* g : granges) {
        bonus += g->getCapacityContribution();
    }

    return baseLimit + bonus;
}


/**
 * @brief Applique la production d'un tour à tous les bâtiments actifs et plafonne les stocks.
 *
 * Pour chaque bâtiment enregistré :
 *  - Les bâtiments en construction sont ignorés.
 *  - Les bâtiments invalides (manque de travailleurs, etc.) sont ignorés.
 *  - Les bâtiments produisant FOOD sont ignorés (gérés par FoodManager).
 *  - La production est multipliée par deltaTime et ajoutée au stock.
 *  - Le stock est ensuite plafonné à getMaxCapacity().
 *
 * @param deltaTime Facteur de temps multiplicatif (1.0 pour un tour standard).
 */
void RessourceManager::update(float deltaTime) {
    int limit = getMaxCapacity();

    for (const ProductionBuilding* b : buildings) {
        if (b->isUnderConstruction())
            continue;

        if (!b->isValid())
            continue;

        RessourceType type = b->getProducedResource();

        if (type == FOOD) {
            continue;
        }

        float rate = b->getProduction();
        ressources[type] += rate * deltaTime;

        if (ressources[type] > limit) {
            ressources[type] = static_cast<float>(limit);
        }
    }
}


/**
 * @brief Applique le bonus saisonnier d'automne aux scieries.
 *
 * Pour chaque scierie (LUMBERMILL) active et valide, ajoute 20 % de sa
 * production de base (multiplié par deltaTime) au stock de WOOD, sans
 * appliquer le plafond de capacité (le plafond sera appliqué lors du
 * prochain appel à update()).
 *
 * Émet un message de confirmation sur std::cout capturé par LogBuffer.
 *
 * @param deltaTime Facteur de temps multiplicatif appliqué au bonus.
 */
void RessourceManager::applyAutumnBonus(float deltaTime) {
    for (const ProductionBuilding* b : buildings) {
        if (b->isUnderConstruction() || !b->isValid())
            continue;

        if (b->getType() == LUMBERMILL) {
            float bonus = b->getProduction() * 0.20f * deltaTime;
            ressources[WOOD] += bonus;
        }
    }
    cout << "[AUTOMNE] Bonus de production de bois applique aux scieries (+20%)." << endl;
}


/**
 * @brief Affiche les stocks courants de bois et de pierre sur std::cout.
 *
 * Destinée au débogage et aux logs console. Utilise ressources.at() qui lève
 * std::out_of_range si un type n'a pas été initialisé (ne devrait pas arriver
 * en utilisation normale).
 */
void RessourceManager::displayInformations() const {
    cout << "--- Production ---" << endl;
    cout << "  Bois       : " << ressources.at(WOOD)  << endl;
    cout << "  Pierre     : " << ressources.at(STONE) << endl;
    cout << "------------------" << endl;
}


/**
 * @brief Retourne le stock actuel d'un type de ressource.
 *
 * Effectue une recherche dans la map interne. Si le type n'est pas présent
 * (jamais initialisé), retourne 0.
 *
 * @param type Type de ressource à interroger.
 * @return Valeur du stock courant, ou 0.f si le type est inconnu.
 */
float RessourceManager::getTotalStockForResource(RessourceType type) const {
    auto it = ressources.find(type);
    if (it == ressources.end()) return 0.f;
    return it->second;
}

void RessourceManager::addRessources(RessourceType type, float amount) {
    int limit = getMaxCapacity();
    ressources[type] += amount;
    // On s'assure de ne pas dépasser la limite de tes granges !
    if (ressources[type] > limit) {
        ressources[type] = static_cast<float>(limit);
    }
}