/**
 * @file RessourceType.h
 * @brief Déclaration de l'énumération RessourceType.
 */

#ifndef RESOURCE_TYPE_H
#define RESOURCE_TYPE_H

/**
 * @enum RessourceType
 * @brief Enumération de tous les types de ressources manipulables dans le jeu.
 * * Utilisée à la fois pour définir ce que génère un bâtiment, le contenu d'une 
 * tuile de la carte (Tile), et les stocks du gestionnaire de ressources.
 */
enum RessourceType {
    FOOD,   ///< Nourriture (gérée séparément par le FoodManager).
    WOOD,   ///< Bois de construction et de chauffage (géré par le RessourceManager).
    STONE,  ///< Pierre de construction (gérée par le RessourceManager).
    NONE    ///< Absence de ressource (ex: une tuile d'herbe vide).
};

#endif