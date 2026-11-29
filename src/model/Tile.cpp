#include "Tile.h"

Tile::Tile() {
    ressource = NONE;
}

RessourceType Tile::getTileType() const {
    return ressource;
}

void Tile::setTileType(RessourceType value) {
    ressource = value;
}

bool Tile::isEmpty() const {
    return ressource == NONE;
}