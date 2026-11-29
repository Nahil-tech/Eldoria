#include "Game.h"
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "Season.h"
using namespace std;



//  Constructeurs


Game::Game()
    : map(25, 25, 15, 15),
      village(),
      ressourceSystem(village),
      populationSystem(village),
      foodSystem(&populationSystem, &ressourceSystem, &village),
      deltaTime(1.0f),
      turn(0),
      currentSeason(SPRING)
{
}


Game::Game(int mapH, int mapW, int nbWood, int nbMine, float dt)
    : map(mapH, mapW, nbWood, nbMine),
      village(),
      ressourceSystem(village),
      populationSystem(village),
      foodSystem(&populationSystem, &ressourceSystem, &village),
      deltaTime(dt),
      turn(0),
      currentSeason(SPRING)
{
}


//  Getters


int Game::getTurn() const {
    return turn;
}

float Game::getDeltaTime() const {
    return deltaTime;
}

Season Game::getCurrentSeason() const {
    return currentSeason;
}

const Map& Game::getmap() const {
    return map;
}

const Village& Game::getVillage() const {
    return village;
}

const RessourceManager& Game::getRessourceSystem() const {
    return ressourceSystem;
}

const PopulationManager& Game::getPopulationSystem() const {
    return populationSystem;
}

const FoodManager& Game::getFoodSystem() const {
    return foodSystem;
}


//  Saisons


std::string seasonName(Season s) {
    switch (s) {
        case SPRING: return "Printemps";
        case SUMMER: return "Ete";
        case AUTUMN: return "Automne";
        case WINTER: return "Hiver";
    }
    return "Inconnue";
}

Season Game::computeSeason() const {
    int cyclePos = turn % (SEASON_DURATION * 4);
    if (cyclePos < SEASON_DURATION)              return SPRING;
    if (cyclePos < SEASON_DURATION * 2)          return SUMMER;
    if (cyclePos < SEASON_DURATION * 3)          return AUTUMN;
    return WINTER;
}


float Game::applySeason() {
    Season prev = currentSeason;
    currentSeason = computeSeason();

    // Annonce d'un changement de saison
    if (currentSeason != prev) {
        cout << endl;
        
        cout << "  Nouvelle saison : " << seasonName(currentSeason) << endl;
        
    }

    float foodMultiplier = 1.0f;

    switch (currentSeason) {

        // ── PRINTEMPS : aucun effet particulier 
        case SPRING:
            break;

        // ── ETE : +50% de production de nourriture (Farms) 
        case SUMMER:
            foodMultiplier = 1.5f;
            break;

        // ── AUTOMNE : +20% de production de bois (Lumbermills) 
        case AUTUMN:
            ressourceSystem.applyAutumnBonus(deltaTime);
            break;

        // ── HIVER : chaque maison consomme du bois (chauffage) 
        case WINTER: {
            int nbMaisons = 0;
            for (size_t i = 0; i < village.size(); ++i) {
                if (dynamic_cast<ResidentialBuilding*>(village[i]) &&
                    !village[i]->isUnderConstruction())
                    ++nbMaisons;
            }

            // 2 unités de bois par maison par tour
            float woodCost = static_cast<float>(nbMaisons) * 2.0f;

            if (woodCost > 0.0f) {
                bool ok = ressourceSystem.consumeRessources(WOOD, woodCost);
                if (!ok) {
                    cout << "[HIVER] Pas assez de bois pour chauffer les maisons ! "
                         << "(" << nbMaisons << " maisons, "
                         << woodCost << " bois requis)" << endl;
                    // Pénalité : chaque maison sans chauffage tue 1 habitant
                    for (int m = 0; m < nbMaisons; ++m) {
                        int jobless = populationSystem.getJoblessNumber();
                        int workers = populationSystem.getWorkersNumber();
                        if (jobless > 0) {
                            populationSystem.removeJobless(1);
                        } else if (workers > 0) {
                            populationSystem.removeWorker(1);
                        }
                    }
                    cout << "[HIVER] " << nbMaisons
                         << " habitant(s) mort(s) de froid !" << endl;
                } else {
                    cout << "[HIVER] " << woodCost
                         << " bois consomme pour le chauffage ("
                         << nbMaisons << " maison(s))." << endl;
                }
            }
            break;
        }
    }

    return foodMultiplier;
}


//  Construction


int Game::countBuildingsUnderConstruction() const {
    int count = 0;
    for (size_t i = 0; i < village.size(); ++i) {
        if (village[i]->isUnderConstruction())
            ++count;
    }
    return count;
}


void Game::addProductionBuilding(const ProductionBuilding& building) {
    if (!map.checkPlacement(building)) {
        throw runtime_error(
            "Impossible de placer ce batiment : la tuile n'est pas compatible !"
        );
    }

    if (populationSystem.getJoblessNumber() < building.getWorkerCost()) {
        throw runtime_error(
            "Pas assez de travailleurs disponibles pour construire ce batiment "
            "(jobless insuffisants)."
        );
    }

    if (countBuildingsUnderConstruction() >= MAX_CONCURRENT_CONSTRUCTIONS) {
        throw runtime_error(
            "Limite atteinte : " + to_string(MAX_CONCURRENT_CONSTRUCTIONS) +
            " batiments sont deja en cours de construction."
        );
    }

    float costWood  = 0.f;
    float costStone = 0.f;

    if (building.getType() == FARM) {
        costWood  = 5.f;
        costStone = 5.f;
    } else if (building.getType() == MINE) {
        costWood  = 10.f;
        costStone = 15.f;
    } else if (building.getType() == LUMBERMILL) {
        costWood  = 10.f;
        costStone = 10.f;
    }

    if (ressourceSystem.getTotalStockForResource(WOOD)  < costWood ||
        ressourceSystem.getTotalStockForResource(STONE) < costStone) {
        throw runtime_error(
            "Ressources insuffisantes pour construire ce batiment "
            "(bois : " + to_string((int)costWood) +
            ", pierre : " + to_string((int)costStone) + " requis)."
        );
    }

    ressourceSystem.consumeRessources(WOOD,  costWood);
    ressourceSystem.consumeRessources(STONE, costStone);

    village.addBuilding(building);
}


void Game::addResidentialBuilding(const ResidentialBuilding& building) {
    if (!map.checkPlacement(building)) {
        throw runtime_error(
            "Impossible de placer ce batiment : la tuile n'est pas compatible !"
        );
    }

    if (countBuildingsUnderConstruction() >= MAX_CONCURRENT_CONSTRUCTIONS) {
        throw runtime_error(
            "Limite atteinte : " + to_string(MAX_CONCURRENT_CONSTRUCTIONS) +
            " batiments sont deja en cours de construction."
        );
    }

    float costWood  = 10.f;
    float costStone = 5.f;

    if (ressourceSystem.getTotalStockForResource(WOOD)  < costWood ||
        ressourceSystem.getTotalStockForResource(STONE) < costStone) {
        throw runtime_error(
            "Ressources insuffisantes pour construire ce batiment "
            "(bois : " + to_string((int)costWood) +
            ", pierre : " + to_string((int)costStone) + " requis)."
        );
    }

    ressourceSystem.consumeRessources(WOOD,  costWood);
    ressourceSystem.consumeRessources(STONE, costStone);

    village.addBuilding(building);
}

void Game::addStorageBuilding(const StorageBuilding& building) {
    if (!map.checkPlacement(building)) {
        throw runtime_error(
            "Impossible de placer la grange : la tuile n'est pas de l'herbe !"
        );
    }

    if (countBuildingsUnderConstruction() >= MAX_CONCURRENT_CONSTRUCTIONS) {
        throw runtime_error(
            "Limite atteinte : batiments deja en cours de construction."
        );
    }

    // Coût de la grange (exemple : 25 bois, 10 pierre)
    float costWood  = 25.f;
    float costStone = 20.f;

    if (ressourceSystem.getTotalStockForResource(WOOD)  < costWood ||
        ressourceSystem.getTotalStockForResource(STONE) < costStone) {
        throw runtime_error(
            "Ressources insuffisantes pour construire la Grange "
            "(bois : 25, pierre : 10 requis)."
        );
    }

    ressourceSystem.consumeRessources(WOOD,  costWood);
    ressourceSystem.consumeRessources(STONE, costStone);

    // On utilise la magie du template de ton ami pour ajouter la grange au village !
    village.addBuildingType<StorageBuilding>(building);
}

void Game::removeBuilding(int index) {
    if (index < 0 || static_cast<size_t>(index) >= village.size()) {
        throw out_of_range("index de batiment invalide.");
    }

    Building* b = village[index];

    if (!b->isUnderConstruction()) {
        populationSystem.onBuildingRemoved(b);

        if (auto pb = dynamic_cast<const ProductionBuilding*>(b)) {
            ressourceSystem.onBuildingRemoved(pb);
        }
    }

    village.removeBuilding(index);
}


//  Revalidation des bâtiments

void Game::revalidateBuildings() {
    vector<ProductionBuilding*> prodBuildings;
    for (size_t i = 0; i < village.size(); ++i) {
        if (auto pb = dynamic_cast<ProductionBuilding*>(village[i])) {
            if (!pb->isUnderConstruction()) {
                prodBuildings.push_back(pb);
            }
        }
    }

    if (prodBuildings.empty())
        return;

    stable_sort(prodBuildings.begin(), prodBuildings.end(),
        [](const ProductionBuilding* a, const ProductionBuilding* b) {
            return a->getWorkerCost() < b->getWorkerCost();
        });

    int disponibles = populationSystem.getWorkersNumber()
                    + populationSystem.getJoblessNumber();

    for (ProductionBuilding* pb : prodBuildings) {
        int cost = pb->getWorkerCost();
        if (disponibles >= cost) {
            disponibles -= cost;
            if (!pb->isValid()) {
                pb->setValid(true);
                cout << "[REACTIVATION] Batiment (" << pb->getX() << ","
                     << pb->getY() << ") est de nouveau actif." << endl;
            }
        } else {
            if (pb->isValid()) {
                pb->setValid(false);
                cout << "[DESACTIVATION] Batiment (" << pb->getX() << ","
                     << pb->getY() << ") desactive : plus assez de travailleurs." << endl;
            }
        }
    }
}


//  Boucle principale


void Game::update() {
    // 1. Avancer les timers de construction
    for (size_t i = 0; i < village.size(); ++i) {
        Building* b = village[i];
        if (b->isUnderConstruction()) {
            bool justFinished = b->tickConstruction(deltaTime);
            if (justFinished) {
                if (auto pb = dynamic_cast<ProductionBuilding*>(b)) {
                    ressourceSystem.onBuildingAdded(pb);
                    populationSystem.onBuildingAdded(pb);
                } else if (auto rb = dynamic_cast<ResidentialBuilding*>(b)) {
                    populationSystem.onBuildingAdded(rb);
                }
            }
        }
    }

    for (auto it = activeDestructions.begin(); it != activeDestructions.end(); ) {
        it->turnsLeft--;

        if (it->turnsLeft <= 0) {
            if (it->isBuilding) {
                removeBuilding(it->buildingIndex);
            } else {
                Tile t = map.getTile(it->x, it->y);
                // On utilise la fonction addRessources qu'on ajoutera au RessourceManager
                if (t.getTileType() == WOOD) ressourceSystem.addRessources(WOOD, 15);
                if (t.getTileType() == STONE) ressourceSystem.addRessources(STONE, 20);
                t.setTileType(NONE);
                map.setTile(it->x, it->y, t);
            }
            it = activeDestructions.erase(it);
        } else {
            ++it;
        }
    }

    // 2. Appliquer les effets de saison et récupérer le multiplicateur nourriture
    float foodMultiplier = applySeason();

    // 3. Production de ressources (bois, pierre)
    ressourceSystem.update(deltaTime);

    // 4. Production et consommation de nourriture (avec bonus été)
    foodSystem.updateFood(deltaTime, foodMultiplier);

    // 5. Recalculer les bâtiments actifs après une éventuelle famine
    revalidateBuildings();

    ++turn;
}


//  Affichage

void Game::displayState() const {
    cout << "========================================" << endl;
    cout << "  ELDORIA  —  Tour " << turn << endl;
    cout << "  Saison   : " << seasonName(currentSeason)
         << "  (tour " << (turn % (SEASON_DURATION * 4))
         << "/" << (SEASON_DURATION * 4) << " dans le cycle)" << endl;
    cout << "========================================" << endl;

    populationSystem.displayInformations();
    ressourceSystem.displayInformations();
    foodSystem.displayInformations();
    village.displayInformations();

    cout << "========================================" << endl;
}


void Game::displayWorld() const {
    for (int y = 0; y < map.getHeight(); y++) {
        for (int x = 0; x < map.getWidth(); x++) {

            const Building* found = nullptr;
            for (size_t i = 0; i < village.size(); i++) {
                const Building* b = village[i];
                if (b->getX() == x && b->getY() == y) {
                    found = b;
                    break;
                }
            }

            if (found != nullptr) {
                if (dynamic_cast<const ResidentialBuilding*>(found)) {
                    cout << "\033[44m\033[1;37mHH\033[0m";
                } else if (auto pb = dynamic_cast<const ProductionBuilding*>(found)) {
                    switch (pb->getType()) {
                        case FARM:
                            cout << "\033[42m\033[1;33mFM\033[0m";
                            break;
                        case MINE:
                            cout << "\033[100m\033[1;37mMN\033[0m";
                            break;
                        case LUMBERMILL:
                            cout << "\033[43m\033[1;31mLB\033[0m";
                            break;
                    }
                }
            } else {
                switch (map.getTile(x, y).getTileType()) {
                    case NONE:
                        cout << "\033[42m  \033[0m";
                        break;
                    case STONE:
                        cout << "\033[100m  \033[0m";
                        break;
                    case WOOD:
                        cout << "\033[48;5;94m  \033[0m";
                        break;
                    default:
                        cout << "  ";
                        break;
                }
            }
        }
        cout << endl;
    }
}


bool Game::isGameOver() const {
    return turn >= 10 && populationSystem.getTotalPopulationNumber() <= 0;
}


void Game::upgradeBuildingAt(int x, int y) {
    Building* target = nullptr;
    for (size_t i = 0; i < village.size(); ++i) {
        if (village[i]->getX() == x && village[i]->getY() == y) {
            target = village[i];
            break;
        }
    }

    if (target == nullptr) {
        throw runtime_error("Aucun batiment a cette position.");
    }

    if (target->isUnderConstruction()) {
        throw runtime_error("Le batiment est deja en cours de construction/amelioration.");
    }

    // --- 1. DÉFINITION ET VÉRIFICATION DES COÛTS D'AMÉLIORATION ---
    float costWood  = 0.f;
    float costStone = 0.f;

    if (dynamic_cast<ResidentialBuilding*>(target)) {
        costWood  = 10.f;
        costStone = 5.f;
    } else if (dynamic_cast<ProductionBuilding*>(target)) {
        costWood  = 15.f;
        costStone = 10.f;
    } else if (dynamic_cast<StorageBuilding*>(target)) {
        costWood  = 20.f;
        costStone = 15.f;
    }

    // On vérifie si on a assez de ressources
    if (ressourceSystem.getTotalStockForResource(WOOD) < costWood ||
        ressourceSystem.getTotalStockForResource(STONE) < costStone) {
        throw runtime_error("Ressources insuffisantes pour ameliorer ce batiment.");
    }

    // --- 2. GESTION DE LA POPULATION ---
    if (auto pb = dynamic_cast<ProductionBuilding*>(target)) {
        int workersNeededForUpgrade = pb->getWorkerCost();
        if (populationSystem.getJoblessNumber() < workersNeededForUpgrade) {
             throw runtime_error("Pas assez de travailleurs (sans emploi) pour ameliorer ce batiment.");
        }
        populationSystem.onBuildingRemoved(pb);
        ressourceSystem.onBuildingRemoved(pb);
    }
    else if (auto rb = dynamic_cast<ResidentialBuilding*>(target)) {
        populationSystem.onBuildingRemoved(rb);
    }

    // --- 3. CONSOMMATION DES RESSOURCES ET AMÉLIORATION ---
    ressourceSystem.consumeRessources(WOOD, costWood);
    ressourceSystem.consumeRessources(STONE, costStone);
    
    target->upgrade();
    cout << "[ACTION] Batiment ameliore avec succes ! (-" << costWood << " Bois, -" << costStone << " Pierre)" << endl;

    // --- 4. RÉINTÉGRATION DANS LES SYSTÈMES ---
    if (auto pb = dynamic_cast<ProductionBuilding*>(target)) {
        populationSystem.onBuildingAdded(pb);
        ressourceSystem.onBuildingAdded(pb);
    }
    else if (auto rb = dynamic_cast<ResidentialBuilding*>(target)) {
        populationSystem.onBuildingAdded(rb);
    }
}

void Game::destroyAt(int x, int y) {
    // Vérifier si une destruction est déjà lancée sur cette case
    for(const auto& d : activeDestructions) if(d.x == x && d.y == y) return;

    PendingDestruction pd = {x, y, 0, false, -1};

    // 1. Chercher si c'est un bâtiment
    for (size_t i = 0; i < village.size(); ++i) {
        if (village[i]->getX() == x && village[i]->getY() == y) {
            pd.isBuilding = true;
            pd.buildingIndex = static_cast<int>(i);
            
            Building* b = village[i];
            if (dynamic_cast<ResidentialBuilding*>(b)) pd.turnsLeft = 10;
            else if (auto pb = dynamic_cast<ProductionBuilding*>(b)) {
                if (pb->getType() == FARM) pd.turnsLeft = 3;
                else pd.turnsLeft = 15; // Mine et Scierie
            } else pd.turnsLeft = 10; // Par défaut (Grange)

            activeDestructions.push_back(pd);
            cout << "[ACTION] Destruction lancee (" << pd.turnsLeft << " tours)." << endl;
            return;
        }
    }

    // 2. Chercher si c'est une ressource naturelle
    Tile t = map.getTile(x, y);
    if (t.getTileType() == WOOD || t.getTileType() == STONE) {
        pd.turnsLeft = 6;
        activeDestructions.push_back(pd);
        cout << "[ACTION] Nettoyage lance (" << pd.turnsLeft << " tours)." << endl;
    }
}