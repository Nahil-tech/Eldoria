#ifndef BUILDING_H
#define BUILDING_H

#include <iostream>
#include <cassert>
#include <stdexcept>

/**
 * @class Building
 * @brief Classe représentant un bâtiment générique dans le jeu.
 *
 * Un bâtiment possède une position (x, y), un niveau, un temps de construction
 * restant et un état de validité (actif ou désactivé).
 */
class Building {
protected:
    int x, y; ///< Coordonnées du bâtiment
    int level; ///< Niveau du bâtiment

    float constructionTimeLeft; ///< Temps restant avant la fin de construction

    bool valid; ///< true = actif, false = désactivé (ex : manque de travailleurs)

    /**
     * @brief Valide un niveau donné.
     * @param lvl Niveau à vérifier
     * @return Le niveau validé
     * @throw std::invalid_argument si lvl <= 0
     */
    static int validateLevel(int lvl);

public:
    static constexpr float CONSTRUCTION_TIME_PER_LEVEL = 5.0f; ///< Temps de construction par niveau

    /**
     * @brief Constructeur avec position et niveau
     * @param posX Coordonnée X
     * @param posY Coordonnée Y
     * @param lvl Niveau initial
     */
    Building(int posX, int posY, int lvl);

    /**
     * @brief Constructeur avec niveau par défaut (1)
     * @param posX Coordonnée X
     * @param posY Coordonnée Y
     */
    Building(int posX, int posY);

    /**
     * @brief Destructeur virtuel par défaut.
     *
     * Indispensable car Building est une classe de base destinée à être héritée 
     * (polymorphisme). Il garantit que les destructeurs des classes filles 
     * (comme ProductionBuilding ou ResidentialBuilding) seront correctement 
     * appelés lors de la destruction d'un pointeur de type Building*, 
     * évitant ainsi les fuites de mémoire.
     */
    virtual ~Building() = default;

    /// @return Coordonnée X
    int getX() const;

    /// @return Coordonnée Y
    int getY() const;

    /// @return Niveau du bâtiment
    int getLevel() const;

    /**
     * @brief Définit le niveau du bâtiment
     * @param value Nouveau niveau
     */
    void setLevel(int value);

    /**
     * @brief Améliore le bâtiment (level++)
     */
    void upgrade();

    /**
     * @brief Indique si le bâtiment est en construction
     * @return true si en construction
     */
    bool isUnderConstruction() const;

    /**
     * @brief Met à jour le temps de construction
     * @param deltaTime Temps écoulé
     * @return true si la construction vient de se terminer
     */
    bool tickConstruction(float deltaTime);

    /// @return Temps restant de construction
    float getConstructionTimeLeft() const;

    /// @return true si le bâtiment est actif
    bool isValid() const;

    /**
     * @brief Définit l'état du bâtiment
     * @param value true = actif, false = désactivé
     */
    void setValid(bool value);

    /**
     * @brief Affiche les informations du bâtiment
     */
    virtual void displayInformations() const;

    /**
     * @brief Tests de régression de la classe
     */
    static void testRegressions();
};

#endif