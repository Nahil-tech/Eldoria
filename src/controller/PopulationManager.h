/**
 * @file PopulationManager.h
 * @brief Déclaration de la classe PopulationManager.
 *
 * Ce fichier contient la classe qui gère la population du village.
 * Elle suit le nombre total d'habitants, les travailleurs affectés
 * aux bâtiments de production, et les sans-emploi disponibles.
 */

#ifndef POPULATION_MANAGER_H
#define POPULATION_MANAGER_H

#include <vector>
#include <algorithm>
#include "Village.h"

#include "RessourceManager.h"
#include "storageBuilding.h" // INDISPENSABLE pour lire les granges !
#include <iostream>

using namespace std;

/**
 * @class PopulationManager
 * @brief Gère la population du village (travailleurs et sans-emploi).
 *
 * La population se divise en deux catégories : les travailleurs (workers)
 * qui sont affectés à des bâtiments de production, et les sans-emploi
 * (jobless) qui sont disponibles pour de nouvelles constructions.
 *
 * Quand un bâtiment résidentiel est ajouté, il génère des sans-emploi.
 * Quand un bâtiment de production est ajouté, il convertit des sans-emploi
 * en travailleurs selon son coût en main-d'œuvre.
 */
class PopulationManager {
    private:
        /// Nombre total d'habitants dans le village.
        int totalPopulation;

        /// Nombre de travailleurs affectés à des bâtiments de production.
        int workers;

        /// Nombre d'habitants sans emploi, disponibles pour travailler.
        int jobless;

    public:
        /**
         * @brief Ajoute des habitants sans emploi au village.
         *
         * Incrémente à la fois jobless et totalPopulation.
         *
         * @param value Nombre d'habitants à ajouter (doit être >= 0).
         * @throws std::out_of_range Si value est négatif.
         */
        void addJobless(int value);

        /**
         * @brief Convertit des sans-emploi en travailleurs.
         *
         * Prend autant de sans-emploi que possible sans dépasser le
         * nombre disponible. Ne crée pas de travailleurs ex nihilo.
         *
         * @param value Nombre de travailleurs souhaités (doit être >= 0).
         * @throws std::out_of_range Si value est négatif.
         */
        void addWorker(int value);

        /**
         * @brief Supprime des sans-emploi du village.
         *
         * Retire au maximum ce qui existe. Décrémente totalPopulation.
         *
         * @param value Nombre de sans-emploi à retirer (doit être >= 0).
         * @throws std::out_of_range Si value est négatif.
         */
        void removeJobless(int value);

        /**
         * @brief Rétrograde des travailleurs en sans-emploi.
         *
         * Retire au maximum ce qui existe et les repasse en jobless.
         * Ne modifie pas totalPopulation.
         *
         * @param value Nombre de travailleurs à retirer (doit être >= 0).
         * @throws std::out_of_range Si value est négatif.
         */
        void removeWorker(int value);

        /**
         * @brief Constructeur initialisant la population depuis l'état du village.
         *
         * Parcourt les bâtiments résidentiels pour générer les sans-emploi
         * (5 habitants par niveau de maison), puis les bâtiments de production
         * pour affecter des travailleurs selon leur coût.
         *
         * @param village Référence constante vers le village à analyser.
         */
        PopulationManager(const Village& village);

        /**
         * @brief Notifie le gestionnaire qu'un bâtiment vient d'être ajouté.
         *
         * Si c'est une maison, ajoute des sans-emploi.
         * Si c'est un bâtiment de production, convertit des sans-emploi
         * en travailleurs.
         *
         * @param b Pointeur vers le bâtiment ajouté (ne doit pas être nullptr).
         * @throws std::invalid_argument Si b est nullptr ou d'un type non géré.
         */
        void onBuildingAdded(const Building* b);

        /**
         * @brief Notifie le gestionnaire qu'un bâtiment vient d'être retiré.
         *
         * Si c'est une maison, supprime les sans-emploi correspondants.
         * Si c'est un bâtiment de production, rétrograde les travailleurs
         * associés en sans-emploi.
         *
         * @param b Pointeur vers le bâtiment retiré (ne doit pas être nullptr).
         * @throws std::invalid_argument Si b est nullptr ou d'un type non géré.
         */
        void onBuildingRemoved(const Building* b);

        /**
         * @brief Retourne le nombre total d'habitants.
         * @return Somme de workers et jobless.
         */
        int getTotalPopulationNumber() const;

        /**
         * @brief Retourne le nombre de travailleurs actifs.
         * @return Nombre de travailleurs affectés à des bâtiments.
         */
        int getWorkersNumber() const;

        /**
         * @brief Retourne le nombre de sans-emploi disponibles.
         * @return Nombre d'habitants sans affectation.
         */
        int getJoblessNumber() const;

        /**
         * @brief Affiche l'état de la population sur la sortie standard.
         *
         * Affiche le total, les travailleurs et les sans-emploi.
         */
        void displayInformations() const;
};


#endif