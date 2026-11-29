/**
 * @file Tile.h
 * @brief Déclaration de la classe Tile représentant une case de la carte.
 */

#ifndef TILE_H
#define TILE_H

#include "RessourceType.h"

/**
 * @class Tile
 * @brief Représente une tuile individuelle sur la grille du jeu.
 *
 * Une tuile peut être vide (herbe) ou contenir une ressource naturelle
 * exploitable comme du bois (forêt) ou de la pierre (rocher).
 */
class Tile {
    private:
        /// Type de la ressource présente sur la case (NONE si herbe).
        RessourceType ressource;

    public:
        /**
         * @brief Constructeur par défaut.
         * Initialise la tuile avec un type NONE (vide/herbe).
         */
        Tile();

        /**
         * @brief Obtient le type de ressource de la tuile.
         * @return Le RessourceType contenu sur cette case.
         */
        RessourceType getTileType() const;

        /**
         * @brief Modifie le type de ressource de la tuile.
         * @param value Le nouveau RessourceType à assigner.
         */
        void setTileType(RessourceType value);

        /**
         * @brief Vérifie si la tuile est vide (constructible).
         * @return true si la tuile est de type NONE, false sinon.
         */
        bool isEmpty() const;
};

#endif