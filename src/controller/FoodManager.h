/**
 * @file FoodManager.h
 * @brief Déclaration de la classe FoodManager.
 *
 * La classe FoodManager gère la production et la consommation de nourriture
 * dans le village. Elle interagit avec le PopulationManager pour connaître
 * le nombre d'habitants consommateurs, avec le RessourceManager pour les
 * informations globales, et avec le Village pour accéder aux bâtiments
 * de production alimentaire (fermes).
 *
 * En cas de famine (stock négatif), un habitant meurt automatiquement.
 */

#ifndef FOOD_MANAGER_H
#define FOOD_MANAGER_H

#include <unordered_map>
#include "FoodType.h"
#include "PopulationManager.h"
#include "RessourceManager.h"
#include "Village.h"


/**
 * @class FoodManager
 * @brief Gestionnaire de la nourriture du village.
 *
 * Calcule chaque tour la production des fermes actives, applique un
 * multiplicateur saisonnier (ex : +50% en été), puis déduit la
 * consommation des habitants. Si le stock passe en dessous de zéro,
 * un mécanisme de famine supprime un habitant.
 *
 * @note La nourriture de type FOOD n'est pas suivie par RessourceManager ;
 *       c'est FoodManager qui en est le seul responsable.
 */
class FoodManager {
    private:
        /// Stock total de nourriture (toutes espèces confondues).
        float totalFood;

        /// Nombre total d'habitants (mis à jour à chaque tour).
        int totalPopulation;

        /// Stocks par type de nourriture (ex : CORN).
        std::unordered_map<FoodType, float> foods;

        /// Pointeur vers le gestionnaire de population (non-propriétaire).
        PopulationManager* populationManager;

        /// Pointeur constant vers le gestionnaire de ressources (non-propriétaire).
        const RessourceManager* ressourceManager;

        /// Pointeur constant vers le village (non-propriétaire).
        const Village* village;

    public:
        /**
         * @brief Constructeur de FoodManager.
         *
         * Initialise le gestionnaire avec 50 unités de maïs (CORN) par défaut.
         * Lance une exception si l'un des pointeurs fournis est nul.
         *
         * @param pm Pointeur vers le PopulationManager (ne doit pas être nullptr).
         * @param rm Pointeur constant vers le RessourceManager (ne doit pas être nullptr).
         * @param v  Pointeur constant vers le Village (ne doit pas être nullptr).
         * @throws std::invalid_argument Si l'un des paramètres est nullptr.
         */
        FoodManager(PopulationManager* pm, const RessourceManager* rm, const Village* v);

        /**
         * @brief Met à jour la nourriture pour ce tour.
         *
         * Étapes effectuées :
         * 1. Collecte la production des fermes actives et non en construction,
         *    multipliée par @p foodMultiplier.
         * 2. Déduit la consommation (1 unité × population × deltaTime).
         * 3. Recalcule le total global.
         * 4. Si le total est négatif, déclenche une famine : supprime un
         *    habitant (sans-emploi en priorité, sinon travailleur) et
         *    remet le stock à zéro.
         *
         * @param deltaTime       Pas de temps du tour (en secondes de jeu).
         * @param foodMultiplier  Multiplicateur saisonnier de production
         *                        (1.5f en été pour +50%, 1.0f sinon).
         */
        void updateFood(float deltaTime, float foodMultiplier = 1.0f);

        /**
         * @brief Retourne le stock total de nourriture.
         *
         * @return Stock total arrondi à l'entier inférieur (cast int depuis float).
         */
        int getTotalFood() const;

        /**
         * @brief Affiche l'état de la nourriture sur la sortie standard.
         *
         * Affiche le total global et le stock par type (CORN).
         */
        void displayInformations() const;
};


#endif