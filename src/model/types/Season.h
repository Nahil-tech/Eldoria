/**
 * @file Season.h
 * @brief Déclaration de l'énumération Season et de ses fonctions utilitaires.
 */

#ifndef SEASON_H
#define SEASON_H

#include <string>

/**
 * @enum Season
 * @brief Enumération des quatre saisons du jeu.
 * * Chaque saison dure 30 tours (pour un cycle complet de 120 tours) 
 * et applique des modificateurs spécifiques (bonus d'été, malus d'hiver, etc.).
 */
enum Season {
    SPRING, ///< Printemps : tours 0 à 29 (Saison neutre).
    SUMMER, ///< Été : tours 30 à 59 (Bonus de production de nourriture).
    AUTUMN, ///< Automne : tours 60 à 89 (Bonus de production de bois).
    WINTER  ///< Hiver : tours 90 à 119 (Consommation de bois pour le chauffage, risque de froid).
};

/**
 * @brief Convertit une valeur de l'énumération Season en chaîne de caractères lisible.
 * @param s La saison à convertir.
 * @return Une chaîne de caractères contenant le nom de la saison (ex: "Printemps").
 */
std::string seasonName(Season s);

#endif