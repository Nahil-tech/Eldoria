/**
 * @file Map.h
 * @brief Déclaration de la classe Map gérant la carte du jeu.
 */

#ifndef MAP_H
#define MAP_H

#include <vector>
#include "Tile.h"
#include "Building.h"
#include "ProductionBuilding.h"
#include "ResidentialBuilding.h"

using namespace std;

/**
 * @class Map
 * @brief Représente la grille de jeu contenant les tuiles.
 *
 * La carte gère la génération du terrain avec ses ressources naturelles
 * et permet de vérifier si un emplacement est valide pour y construire un bâtiment.
 */
class Map {
    private:
        int height; ///< Hauteur de la carte en nombre de tuiles.
        int width;  ///< Largeur de la carte en nombre de tuiles.
        
        /// Grille de jeu unidimensionnelle contenant les tuiles.
        vector<Tile> grille;

        /**
         * @brief Valide et corrige la hauteur de la carte.
         * @param h Hauteur souhaitée.
         * @return Une hauteur valide (minimum 1).
         */
        static int validateHeight(int h);

        /**
         * @brief Valide et corrige la largeur de la carte.
         * @param w Largeur souhaitée.
         * @return Une largeur valide (minimum 1).
         */
        static int validateWidth(int w);

    public:
        /**
         * @brief Constructeur créant une carte vide de dimensions données.
         * @param h Hauteur de la carte.
         * @param w Largeur de la carte.
         */
        Map(int h, int w);

        /**
         * @brief Constructeur par défaut.
         */
        Map();

        /**
         * @brief Constructeur générant une carte avec des ressources naturelles aléatoires.
         * @param x Hauteur de la carte.
         * @param y Largeur de la carte.
         * @param nbWood Pourcentage cible de tuiles générées avec du bois.
         * @param nbMine Pourcentage cible de tuiles générées avec de la pierre.
         */
        Map(int x, int y, int nbWood, int nbMine);
        
        /** @brief Retourne la hauteur de la carte. */
        int getHeight() const;
        
        /** @brief Modifie la hauteur de la carte. */
        void setHeight(int value);

        /** @brief Retourne la largeur de la carte. */
        int getWidth() const;
        
        /** @brief Modifie la largeur de la carte. */
        void setWidth(int value);

        /**
         * @brief Récupère une tuile à des coordonnées spécifiques.
         * @param x Coordonnée X.
         * @param y Coordonnée Y.
         * @return La tuile correspondante.
         */
        Tile getTile(int x, int y) const;

        /**
         * @brief Modifie une tuile à des coordonnées spécifiques.
         * @param x Coordonnée X.
         * @param y Coordonnée Y.
         * @param value La nouvelle tuile à assigner.
         */
        void setTile(int x, int y, Tile value);

        /**
         * @brief Vérifie si un bâtiment peut être placé sur ses coordonnées (x,y).
         * * Les fermes et maisons se placent sur l'herbe (NONE). Les mines sur la pierre (STONE).
         * Les scieries sur le bois (WOOD).
         * @param b Le bâtiment à vérifier.
         * @return true si le placement est valide, false sinon.
         */
        bool checkPlacement(const Building& b) const;
};

#endif