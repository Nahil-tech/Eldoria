/**
 * @file Game.h
 * @brief Déclaration de la classe Game.
 *
 * La classe Game est le cœur du jeu Eldoria. Elle orchestre tous les
 * sous-systèmes : la carte (Map), le village (Village), la gestion des
 * ressources (RessourceManager), de la population (PopulationManager)
 * et de la nourriture (FoodManager).
 *
 * Elle gère également le cycle des saisons (SPRING → SUMMER → AUTUMN → WINTER),
 * la construction et l'amélioration des bâtiments, ainsi que la boucle
 * principale de jeu via la méthode update().
 */

#ifndef GAME_H
#define GAME_H

#include "Map.h"
#include "Village.h"
#include "ProductionBuilding.h"
#include "ResidentialBuilding.h"
#include "storageBuilding.h"
#include "RessourceManager.h"
#include "PopulationManager.h"
#include "FoodManager.h"
#include "Season.h"
#include <string>
#include <vector>


/**
 * @class Game
 * @brief Classe principale du jeu Eldoria.
 *
 * Centralise et coordonne tous les systèmes du jeu :
 * - La carte de tuiles (Map)
 * - Le village et ses bâtiments (Village)
 * - La production de ressources (RessourceManager)
 * - La gestion de la population (PopulationManager)
 * - La gestion de la nourriture (FoodManager)
 * - Le cycle des saisons et leurs effets
 *
 * La boucle principale repose sur update() qui avance d'un tour la
 * simulation complète.
 */
class Game {
    private:
        /// Carte du monde contenant les tuiles de ressources.
        Map map;

        /// Village regroupant tous les bâtiments construits.
        Village village;

        /// Gestionnaire de production et de stock de ressources (bois, pierre).
        RessourceManager ressourceSystem;

        /// Gestionnaire de la population (travailleurs, sans-emploi).
        PopulationManager populationSystem;

        /// Gestionnaire de la nourriture (production, consommation, famine).
        FoodManager foodSystem;

        /// Pas de temps appliqué à chaque tour de simulation.
        float deltaTime;

        /// Numéro du tour courant (commence à 0).
        int turn;

        // ── Saisons 

        /**
         * @brief Durée d'une saison en nombre de tours.
         *
         * Un cycle complet (4 saisons) dure donc `4 * SEASON_DURATION` tours.
         */
        static constexpr int SEASON_DURATION = 30;

        /// Saison actuellement active.
        Season currentSeason;

        /**
         * @brief Calcule la saison correspondant au tour courant.
         *
         * Utilise la position dans le cycle `turn % (SEASON_DURATION * 4)` :
         * - [0, 30[   → SPRING
         * - [30, 60[  → SUMMER
         * - [60, 90[  → AUTUMN
         * - [90, 120[ → WINTER
         *
         * @return La saison calculée.
         */
        Season computeSeason() const;

        /**
         * @brief Applique les effets de la saison courante.
         *
         * Effets par saison :
         * - **SPRING** : aucun effet particulier.
         * - **SUMMER** : retourne un multiplicateur de nourriture de 1.5f (+50%).
         * - **AUTUMN** : appelle RessourceManager::applyAutumnBonus() (+20% bois).
         * - **WINTER** : chaque maison consomme 2 unités de bois pour le
         *   chauffage. En cas de manque, les habitants meurent de froid.
         *
         * Affiche un message lors d'un changement de saison.
         *
         * @return Multiplicateur à appliquer à la production de nourriture
         *         (1.5f en été, 1.0f sinon).
         */
        float applySeason();

        

        /**
         * @brief Compte le nombre de bâtiments actuellement en construction.
         *
         * @return Nombre de bâtiments dont isUnderConstruction() est vrai.
         */
        int countBuildingsUnderConstruction() const;

        /**
         * @brief Recalcule quels bâtiments de production sont actifs.
         *
         * Trie les bâtiments de production par coût en travailleurs croissant
         * (stable_sort), puis active ceux qui peuvent être alimentés en
         * travailleurs et désactive les autres.
         *
         * Appelée à chaque fin de tour, après la mise à jour de la nourriture,
         * pour refléter d'éventuelles pertes de population.
         */
        void revalidateBuildings();

        struct PendingDestruction {
            int x;               ///< Coordonnée X de l'action.
            int y;               ///< Coordonnée Y de l'action.
            int turnsLeft;       ///< Nombre de tours restants avant la fin de l'action.
            bool isBuilding;     ///< Vrai si la cible est un bâtiment, Faux si c'est un arbre/rocher.
            int buildingIndex;   ///< Index du bâtiment dans le village (-1 si ressource naturelle).
        };

        /// Liste des actions de destruction/nettoyage actuellement en cours.
        std::vector<PendingDestruction> activeDestructions;

    public:
        /**
         * @brief Nombre maximum de constructions simultanées autorisées.
         *
         * Si cette limite est atteinte, toute tentative d'ajout de bâtiment
         * lève une exception std::runtime_error.
         */
        static constexpr int MAX_CONCURRENT_CONSTRUCTIONS = 4;

        /**
         * @brief Constructeur par défaut.
         *
         * Crée une partie avec une carte 25×25 générée aléatoirement
         * (15% bois, 15% pierre), deltaTime = 1.0f, et démarre au tour 0
         * en saison SPRING.
         */
        Game();

        /**
         * @brief Constructeur paramétré.
         *
         * @param mapH   Hauteur de la carte (nombre de tuiles).
         * @param mapW   Largeur de la carte (nombre de tuiles).
         * @param nbWood Pourcentage de tuiles boisées (0–100).
         * @param nbMine Pourcentage de tuiles rocheuses (0–100).
         * @param dt     Pas de temps par tour (défaut : 1.0f).
         */
        Game(int mapH, int mapW, int nbWood, int nbMine, float dt = 1.0f);

        // ── Getters 

        /**
         * @brief Retourne le numéro du tour courant.
         * @return Numéro de tour (entier ≥ 0).
         */
        int getTurn() const;

        /**
         * @brief Retourne le pas de temps utilisé par tour.
         * @return Valeur de deltaTime.
         */
        float getDeltaTime() const;

        /**
         * @brief Retourne la saison actuellement active.
         * @return Valeur de l'énumération Season.
         */
        Season getCurrentSeason() const;

        /**
         * @brief Retourne une référence constante vers la carte.
         * @return Référence constante vers Map.
         */
        const Map& getmap() const;

        /**
         * @brief Retourne une référence constante vers le village.
         * @return Référence constante vers Village.
         */
        const Village& getVillage() const;

        /**
         * @brief Retourne une référence constante vers le gestionnaire de ressources.
         * @return Référence constante vers RessourceManager.
         */
        const RessourceManager& getRessourceSystem() const;

        /**
         * @brief Retourne une référence constante vers le gestionnaire de population.
         * @return Référence constante vers PopulationManager.
         */
        const PopulationManager& getPopulationSystem() const;

        /**
         * @brief Retourne une référence constante vers le gestionnaire de nourriture.
         * @return Référence constante vers FoodManager.
         */
        const FoodManager& getFoodSystem() const;

        // ── Gestion des bâtiments 

        /**
         * @brief Ajoute un bâtiment de production au village.
         *
         * Vérifie dans l'ordre :
         * 1. La compatibilité de placement sur la carte (Map::checkPlacement).
         * 2. La disponibilité de travailleurs sans-emploi suffisants.
         * 3. La limite de constructions simultanées.
         * 4. Les ressources disponibles (bois + pierre selon le type).
         *
         * Coûts de construction :
         *  Type         Bois  Pierre 
         *  FARM          5      5    
         *  MINE         10     15
         *  LUMBERMILL   10     10
         *
         * @param building Bâtiment de production à ajouter.
         * @throws std::runtime_error Si l'une des conditions n'est pas remplie.
         */
        void addProductionBuilding(const ProductionBuilding& building);

        /**
         * @brief Ajoute un bâtiment résidentiel au village.
         *
         * Vérifie la compatibilité de placement, la limite de constructions
         * simultanées, et les ressources disponibles (10 bois + 5 pierre).
         *
         * @param building Bâtiment résidentiel à ajouter.
         * @throws std::runtime_error Si l'une des conditions n'est pas remplie.
         */
        void addResidentialBuilding(const ResidentialBuilding& building);

        /**
         * @brief Ajoute une grange (StorageBuilding) au village.
         *
         * Vérifie la compatibilité de placement sur une tuile herbeuse (NONE),
         * la limite de constructions simultanées, et les ressources disponibles
         * (25 bois + 20 pierre).
         *
         * @param building Grange à ajouter.
         * @throws std::runtime_error Si l'une des conditions n'est pas remplie.
         */
        void addStorageBuilding(const StorageBuilding& building);

        /**
         * @brief Supprime le bâtiment situé à l'index donné dans le village.
         *
         * Si le bâtiment n'est pas en construction, notifie les gestionnaires
         * de population et de ressources avant la suppression.
         *
         * @param index Index du bâtiment dans le village (0-based).
         * @throws std::out_of_range Si l'index est invalide.
         */
        void removeBuilding(int index);

        // ── Boucle de jeu 

        /**
         * @brief Avance la simulation d'un tour.
         *
         * Séquence d'exécution par tour :
         * 1. Avance les timers de construction ; notifie les systèmes dès
         *    qu'un bâtiment termine sa construction.
         * 2. Applique les effets de saison (applySeason()).
         * 3. Met à jour la production de ressources (bois, pierre).
         * 4. Met à jour la nourriture (production + consommation + famine).
         * 5. Revalide les bâtiments actifs en fonction des travailleurs restants.
         * 6. Incrémente le compteur de tour.
         */
        void update();

        /**
         * @brief Affiche l'état complet du jeu sur la sortie standard.
         *
         * Affiche le numéro de tour, la saison, puis délègue l'affichage
         * à chaque sous-système (population, ressources, nourriture, village).
         */
        void displayState() const;

        /**
         * @brief Affiche la carte du monde en ASCII coloré dans le terminal.
         *
         * Utilise des codes ANSI pour colorier les tuiles et les bâtiments :
         * - Herbe (NONE)  : fond vert
         * - Pierre (STONE): fond gris
         * - Bois (WOOD)   : fond brun
         * - Maison (HH)   : fond bleu, texte blanc gras
         * - Ferme (FM)    : fond vert, texte jaune gras
         * - Mine (MN)     : fond gris foncé, texte blanc gras
         * - Scierie (LB)  : fond jaune, texte rouge gras
         */
        void displayWorld() const;

        /**
         * @brief Indique si la partie est terminée.
         *
         * La partie est considérée perdue si le tour dépasse 10 et que
         * la population totale est nulle ou négative.
         *
         * @return true si le jeu est terminé, false sinon.
         */
        bool isGameOver() const;

        /**
         * @brief Améliore le bâtiment situé aux coordonnées (x, y).
         *
         * Recherche le bâtiment à la position donnée, vérifie qu'il n'est
         * pas en cours de construction, puis applique un niveau d'amélioration.
         *
         * Pour les bâtiments de production, vérifie que suffisamment de
         * travailleurs sans-emploi sont disponibles, puis met à jour les
         * gestionnaires de ressources et de population.
         *
         * @param x Coordonnée X du bâtiment sur la carte.
         * @param y Coordonnée Y du bâtiment sur la carte.
         * @throws std::runtime_error Si aucun bâtiment n'est trouvé à cette
         *         position, s'il est en construction, ou si les travailleurs
         *         sont insuffisants.
         */
        void upgradeBuildingAt(int x, int y);

        /**
         * @brief Lance la destruction d'un bâtiment ou la récolte d'une ressource (arbre/rocher).
         * * Assigne une durée spécifique selon le type de cible :
         * - Arbre / Rocher : 6 tours (rapporte des ressources à la fin).
         * - Maison : 10 tours.
         * - Ferme : 3 tours.
         * - Mine / Scierie : 15 tours.
         * * @param x Coordonnée X de la cible sur la carte.
         * @param y Coordonnée Y de la cible sur la carte.
         */
        void destroyAt(int x, int y);

        /**
         * @brief Renvoie la liste des destructions en cours (utilisé par le Viewer pour l'affichage).
         * @return Référence constante vers le vecteur des destructions.
         */
        const std::vector<PendingDestruction>& getActiveDestructions() const { return activeDestructions; }
};


#endif