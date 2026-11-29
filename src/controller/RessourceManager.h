#ifndef RESSOURCE_MANAGER_H
#define RESSOURCE_MANAGER_H

#include <vector>
#include <memory>
#include <algorithm>
#include <unordered_map>
#include "Village.h"
#include "ProductionBuilding.h"
#include "RessourceType.h"

/**
 * @brief Gère la production, le stockage et la consommation des ressources non-alimentaires.
 *
 * RessourceManager maintient un stock flottant pour chaque RessourceType (WOOD, STONE)
 * et agrège la production des ProductionBuilding enregistrés. La capacité de stockage
 * est dynamique : une valeur de base (150) augmente grâce aux granges (StorageBuilding)
 * présentes dans le village.
 *
 * La nourriture (FOOD) est délibérément exclue de ce gestionnaire et relève
 * exclusivement de FoodManager.
 *
 * @note Ce gestionnaire ne possède pas les bâtiments : il en conserve des pointeurs
 * bruts non-propriétaires vers des objets dont la durée de vie est gérée par Village.
 */
class RessourceManager {
    private:
        const Village* villagePtr; ///< Pointeur non-propriétaire vers le village, utilisé pour lire les granges.

        std::vector<const ProductionBuilding*> buildings; ///< Liste des bâtiments de production suivis (hors fermes).

        std::unordered_map<RessourceType, float> ressources; ///< Stocks courants par type de ressource.

    public:
        /**
         * @brief Construit le gestionnaire et l'associe à un village.
         *
         * Initialise les stocks de WOOD et STONE à 100 unités chacun.
         * Peuple la liste interne avec les bâtiments de production déjà présents dans le village.
         *
         * @param village Référence constante vers le village dont les bâtiments seront suivis.
         */
        RessourceManager(const Village& village);

        /**
         * @brief Calcule la capacité maximale de stockage pour ce tour.
         *
         * Capacité = valeur de base (150) + somme des contributions de toutes les
         * granges (StorageBuilding) valides présentes dans le village.
         *
         * @return Capacité maximale totale en unités de ressource.
         */
        int getMaxCapacity() const;

        /**
         * @brief Enregistre un nouveau bâtiment de production auprès du gestionnaire.
         *
         * Les bâtiments produisant FOOD sont silencieusement ignorés (gérés par FoodManager).
         * Les bâtiments produisant NONE ou un pointeur null lèvent une exception.
         *
         * @param b Pointeur non-propriétaire vers le bâtiment à enregistrer.
         * @throws std::invalid_argument si b est nullptr ou produit NONE.
         */
        void onBuildingAdded(const ProductionBuilding* b);

        /**
         * @brief Désenregistre un bâtiment de production du gestionnaire.
         *
         * @param b Pointeur vers le bâtiment à retirer.
         * @throws std::invalid_argument si b est nullptr ou introuvable dans la liste.
         */
        void onBuildingRemoved(const ProductionBuilding* b);

        /**
         * @brief Retourne la production totale par tour pour un type de ressource donné.
         *
         * Additionne la production de tous les bâtiments enregistrés produisant ce type,
         * sans tenir compte de leur état (construction, validité) — pour affichage uniquement.
         *
         * @param type Type de ressource à interroger. FOOD lève une exception.
         * @return Production totale en unités par tour.
         * @throws std::invalid_argument si type est FOOD.
         */
        int getTotalProductionForResource(RessourceType type) const;

        /**
         * @brief Retourne le stock actuel d'un type de ressource.
         *
         * @param type Type de ressource à interroger.
         * @return Stock courant en unités (0 si le type est inconnu).
         */
        float getTotalStockForResource(RessourceType type) const;

        /**
         * @brief Consomme une quantité de ressource si le stock est suffisant.
         *
         * @param type   Type de ressource à consommer.
         * @param amount Quantité à déduire du stock.
         * @return true si la consommation a réussi, false si le stock était insuffisant
         *         (le stock n'est alors pas modifié).
         */
        bool consumeRessources(RessourceType type, float amount);

        /**
         * @brief Met à jour les stocks en appliquant la production de tous les bâtiments actifs.
         *
         * Itère sur les bâtiments enregistrés. Les bâtiments en construction ou invalides
         * sont ignorés. La production de chaque bâtiment est multipliée par deltaTime
         * puis ajoutée au stock correspondant, plafonné à getMaxCapacity().
         *
         * @param deltaTime Facteur de temps (généralement 1.0 pour un tour complet).
         */
        void update(float deltaTime);

        /**
         * @brief Applique le bonus d'automne : les scieries produisent 20 % de bois supplémentaire.
         *
         * Parcourt les bâtiments enregistrés et, pour chaque scierie (LUMBERMILL) active,
         * ajoute 20 % de sa production de base multipliée par deltaTime au stock de WOOD.
         * Émet un message de confirmation sur std::cout.
         *
         * Doit être appelée par Game::applySeason() avant update() lors du passage en automne.
         *
         * @param deltaTime Facteur de temps appliqué au bonus de production.
         */
        void applyAutumnBonus(float deltaTime);

        /**
         * @brief Affiche les stocks courants de bois et de pierre sur std::cout.
         *
         * Utilisée à des fins de débogage ou de log console.
         */
        void displayInformations() const;

        /**
         * @brief Ajoute manuellement une quantité de ressource au stock.
         *
         * Utilisée principalement lors de la récolte de ressources naturelles 
         * (destruction d'un arbre ou d'un rocher). Le stock final est 
         * automatiquement plafonné à la capacité maximale (getMaxCapacity()).
         *
         * @param type   Le type de la ressource à ajouter (WOOD ou STONE).
         * @param amount La quantité à ajouter.
         */
        void addRessources(RessourceType type, float amount);
};

#endif