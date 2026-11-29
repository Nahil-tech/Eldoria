/**
 * @file ProductionType.h
 * @brief Déclaration de l'énumération ProductionType.
 */

#ifndef PRODUCTION_TYPE_H
#define PRODUCTION_TYPE_H

/**
 * @enum ProductionType
 * @brief Enumération des différents types de bâtiments de production.
 * * Ces types définissent le comportement, la ressource produite et les coûts 
 * d'un bâtiment de type ProductionBuilding.
 */
enum ProductionType {
    FARM,       ///< Ferme : produit de la nourriture (FOOD).
    MINE,       ///< Mine : produit de la pierre (STONE).
    LUMBERMILL  ///< Scierie : produit du bois (WOOD).
};

#endif