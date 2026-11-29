/**
 * @file ProductionBuilding.h
 * @brief Déclaration de la classe ProductionBuilding.
 */

#ifndef PRODUCTIONBUILDING_H
#define PRODUCTIONBUILDING_H

#include "Building.h"
#include "RessourceType.h"
#include "ProductionType.h"

/**
 * @class ProductionBuilding
 * @brief Représente un bâtiment destiné à la production de ressources.
 * * Hérite de la classe Building. Ces bâtiments consomment de la main-d'œuvre
 * (travailleurs) pour générer une ressource spécifique à chaque tour.
 */
class ProductionBuilding : public Building {
    private:
        ProductionType pType;             ///< Type du bâtiment de production (FARM, MINE, LUMBERMILL).
        RessourceType productedResource;  ///< Type de ressource générée par ce bâtiment.
        int workerCost;                   ///< Nombre de travailleurs nécessaires au fonctionnement.
        int baseProduction;               ///< Quantité de ressources produites par défaut (avant multiplicateurs).

        static int validateWorkerCost(int worker);
        static int validateProduction(int production);

    public:
        /**
         * @brief Constructeur complet d'un bâtiment de production.
         * @param posX Coordonnée X sur la carte.
         * @param posY Coordonnée Y sur la carte.
         * @param t Type de production (Ferme, Mine, etc.).
         * @param lvl Niveau initial du bâtiment.
         */
        ProductionBuilding(int posX, int posY, ProductionType t, int lvl);

        /**
         * @brief Constructeur avec un niveau par défaut de 1.
         */
        ProductionBuilding(int posX, int posY, ProductionType t);

        /** @brief Retourne le coût en travailleurs de ce bâtiment. */
        int getWorkerCost() const;

        /** @brief Retourne la production de base du bâtiment. */
        int getBaseProduction() const;

        /** @brief Retourne la production réelle (souvent liée au niveau du bâtiment). */
        int getProduction() const;

        /** @brief Retourne le type de bâtiment de production. */
        ProductionType getType() const;

        /** @brief Retourne le type de ressource générée par ce bâtiment. */
        RessourceType getProducedResource() const;

        /** @brief Affiche les informations du bâtiment (console). */
        void displayInformations() const override;

        /** @brief Exécute les tests de non-régression de la classe. */
        static void testRegressions();
};

#endif