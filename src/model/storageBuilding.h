/**
 * @file storageBuilding.h
 * @brief Déclaration de la classe StorageBuilding.
 */

#ifndef STORAGEBUILDING_H
#define STORAGEBUILDING_H

#include "Building.h"

/**
 * @class StorageBuilding
 * @brief Représente un bâtiment de stockage (Grange).
 * * Hérite de la classe Building. Permet d'augmenter la limite maximale
 * de stockage des ressources (Bois, Pierre) du RessourceManager.
 */
class StorageBuilding : public Building {
public:
    /** @brief Bonus de capacité offert par le bâtiment pour chaque niveau d'amélioration. */
    static constexpr int CAPACITY_BONUS_PER_LEVEL = 150;

    /**
     * @brief Constructeur de la grange.
     * @param posX Coordonnée X.
     * @param posY Coordonnée Y.
     * @param lvl Niveau initial (défaut: 1).
     */
    StorageBuilding(int posX, int posY, int lvl = 1) : Building(posX, posY, lvl) {}

    /**
     * @brief Calcule le bonus de stockage apporté par cette grange.
     * * Si le bâtiment est en cours de construction, le bonus est de 0.
     * Sinon, il est calculé selon la formule : niveau * CAPACITY_BONUS_PER_LEVEL.
     * * @return Le bonus de capacité (entier).
     */
    int getCapacityContribution() const {
        if (isUnderConstruction()) return 0;
        return level * CAPACITY_BONUS_PER_LEVEL;
    }

    /**
     * @brief Affiche les informations de la grange (console).
     */
    void displayInformations() const override {
        Building::displayInformations();
        std::cout << "   - Type : Grange (Barn)" << std::endl;
        std::cout << "   - Bonus Stockage : +" << getCapacityContribution() << std::endl;
    }
};

#endif