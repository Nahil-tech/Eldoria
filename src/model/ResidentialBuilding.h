/**
 * @file ResidentialBuilding.h
 * @brief Déclaration de la classe ResidentialBuilding.
 */

#ifndef RESIDENTIAL_BUILDING_H
#define RESIDENTIAL_BUILDING_H

#include "Building.h"
#include "ResidentialType.h"

/**
 * @class ResidentialBuilding
 * @brief Représente un bâtiment résidentiel (Maison).
 * * Hérite de la classe Building. Fournit de la population (sans-emploi)
 * à la ville en fonction de son niveau.
 */
class ResidentialBuilding : public Building {
    private:
        ResidentialType rType; ///< Type de la résidence (ex: HOUSE).

    public:
        /**
         * @brief Constructeur complet d'un bâtiment résidentiel.
         * @param posX Coordonnée X.
         * @param posY Coordonnée Y.
         * @param t Type de résidence.
         * @param level Niveau initial du bâtiment.
         */
        ResidentialBuilding(int posX, int posY, ResidentialType t, int level);

        /**
         * @brief Constructeur avec un niveau par défaut de 1.
         */
        ResidentialBuilding(int posX, int posY, ResidentialType t);

        /** @brief Retourne le type de la résidence. */
        ResidentialType getType() const;

        /** @brief Affiche les informations du bâtiment (console). */
        void displayInformations() const override;
};

#endif