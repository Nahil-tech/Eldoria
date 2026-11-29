/**
 * @file PopulationManager.cpp
 * @brief Implémentation de la classe PopulationManager.
 *
 * Gère les flux de population entre les catégories "travailleurs" et
 * "sans-emploi", en réponse aux événements du village (ajout ou suppression
 * de bâtiments, famine, froid).
 */

#include "PopulationManager.h"


/**
 * @brief Ajoute des habitants sans emploi.
 *
 * Les nouveaux habitants arrivent directement dans la catégorie jobless
 * et font augmenter la population totale du même montant.
 *
 * @param value Nombre d'habitants à ajouter.
 * @throws std::out_of_range Si value est négatif.
 */
void PopulationManager::addJobless(int value) {
    if (value < 0)
        throw out_of_range("jobless value cannot be negative");

    jobless += value;
    totalPopulation += value;
}


/**
 * @brief Convertit des sans-emploi en travailleurs.
 *
 * On ne peut convertir que des sans-emploi existants, donc si value
 * dépasse jobless, seul le nombre disponible est converti. La population
 * totale ne change pas puisqu'on déplace juste des habitants d'une
 * catégorie à l'autre.
 *
 * @param value Nombre de travailleurs souhaités.
 * @throws std::out_of_range Si value est négatif.
 */
void PopulationManager::addWorker(int value) {
    if (value < 0)
        throw out_of_range("worker value cannot be negative");

    int taken = min(value, jobless);
    jobless  -= taken;
    workers  += taken;
}


/**
 * @brief Supprime des sans-emploi du village.
 *
 * Utilisée principalement lors de famines ou de morts par le froid. On
 * retire au maximum ce qui existe pour éviter de passer en négatif.
 * La population totale diminue du nombre réellement retiré.
 *
 * @param value Nombre de sans-emploi à retirer.
 * @throws std::out_of_range Si value est négatif.
 */
void PopulationManager::removeJobless(int value) {
    if (value < 0)
        throw out_of_range("jobless value to remove cannot be negative");

    int removed = min(value, jobless);
    jobless         -= removed;
    totalPopulation -= removed;
}


/**
 * @brief Rétrograde des travailleurs en sans-emploi.
 *
 * Appelée quand un bâtiment de production est retiré ou désactivé.
 * Les travailleurs concernés ne disparaissent pas : ils deviennent
 * simplement sans-emploi et restent disponibles pour d'autres bâtiments.
 *
 * @param value Nombre de travailleurs à rétrograder.
 * @throws std::out_of_range Si value est négatif.
 */
void PopulationManager::removeWorker(int value) {
    if (value < 0)
        throw out_of_range("worker value to remove cannot be negative");

    int removed = min(value, workers);
    workers -= removed;
    jobless += removed;
}


/**
 * @brief Constructeur initialisant la population depuis l'état du village.
 *
 * Commence avec une population vide, puis parcourt les bâtiments
 * résidentiels pour ajouter des sans-emploi (5 par niveau de maison),
 * et les bâtiments de production pour les convertir en travailleurs.
 *
 * Ce constructeur est pensé pour reconstruire fidèlement l'état de la
 * population à partir d'un village déjà peuplé de bâtiments.
 *
 * @param village Village dont on veut initialiser la population.
 */
PopulationManager::PopulationManager(const Village& village)
    : totalPopulation(0), workers(0), jobless(0)
{
    vector<const ResidentialBuilding*> buildings = village.getResidentialBuildings();
    vector<const ProductionBuilding*> productionBuildings = village.getProductionBuildings();

    for (const ResidentialBuilding* b : buildings) {
        if (b->getType() == HOUSE)
            addJobless(5 * b->getLevel());
    }

    for (const ProductionBuilding* b : productionBuildings) {
        addWorker(b->getWorkerCost());
    }
}


/**
 * @brief Notifie le gestionnaire qu'un bâtiment vient de terminer sa construction.
 *
 * Selon le type de bâtiment reçu, met à jour la population en conséquence.
 * Pour une maison, de nouveaux habitants sans emploi rejoignent le village.
 * Pour un bâtiment de production, des sans-emploi sont convertis en
 * travailleurs.
 *
 * @param building Bâtiment qui vient d'être ajouté.
 * @throws std::invalid_argument Si building est nullptr ou d'un type non géré.
 */
void PopulationManager::onBuildingAdded(const Building* building) {
    if (!building)
        throw invalid_argument("building cannot be nullptr");

    if (auto rb = dynamic_cast<const ResidentialBuilding*>(building)) {
        if (rb->getType() == HOUSE)
            addJobless(5 * building->getLevel());
    }
    else if (auto pb = dynamic_cast<const ProductionBuilding*>(building)) {
        addWorker(pb->getWorkerCost());
    }
    else {
        throw invalid_argument("cannot directly add a building");
    }
}


/**
 * @brief Notifie le gestionnaire qu'un bâtiment vient d'être retiré.
 *
 * Pour une maison, les sans-emploi qu'elle avait générés sont supprimés.
 * Pour un bâtiment de production, les travailleurs qu'il occupait
 * redeviennent des sans-emploi avant d'être retirés si nécessaire.
 *
 * @param building Bâtiment qui vient d'être retiré.
 * @throws std::invalid_argument Si building est nullptr ou d'un type non géré.
 */
void PopulationManager::onBuildingRemoved(const Building* building) {
    if (!building)
        throw invalid_argument("building cannot be nullptr");

    if (auto rb = dynamic_cast<const ResidentialBuilding*>(building)) {
        if (rb->getType() == HOUSE)
            removeJobless(5 * rb->getLevel());
    }
    else if (auto pb = dynamic_cast<const ProductionBuilding*>(building)) {
        removeWorker(pb->getWorkerCost());
    }
    else {
        throw invalid_argument("cannot directly add a building");
    }
}


/**
 * @brief Retourne le nombre total d'habitants.
 * @return Valeur de totalPopulation.
 */
int PopulationManager::getTotalPopulationNumber() const {
    return totalPopulation;
}


/**
 * @brief Retourne le nombre de sans-emploi disponibles.
 * @return Valeur de jobless.
 */
int PopulationManager::getJoblessNumber() const {
    return jobless;
}


/**
 * @brief Retourne le nombre de travailleurs actifs.
 * @return Valeur de workers.
 */
int PopulationManager::getWorkersNumber() const {
    return workers;
}


/**
 * @brief Affiche l'état courant de la population dans la console.
 *
 * Affiche le total, les travailleurs et les sans-emploi sur trois lignes.
 */
void PopulationManager::displayInformations() const {
    cout << "--- Population ---" << endl;
    cout << "  Total        : " << getTotalPopulationNumber() << endl;
    cout << "  Travailleurs : " << getWorkersNumber() << endl;
    cout << "  Sans emploi  : " << getJoblessNumber() << endl;
    cout << "------------------" << endl;
}