#include "Map.h"
#include "Building.h"
#include "storageBuilding.h"

using namespace std;


int Map::validateHeight(int h) {
    if (h <= 0)
        throw invalid_argument("height must be > 0");
    return h;
}


int Map::validateWidth(int h) {
    if (h <= 0)
        throw invalid_argument("witdh must be > 0");
    return h;
}


Map::Map(int h, int w)
    : height(validateHeight(h)), width(validateWidth(w)), grille(h * w)
{
}


Map::Map(): Map(50, 50)
{
}


Map::Map(int w, int h, int nbWood, int nbMine): Map(h, w) {
    if (nbWood < 0 || nbMine < 0) {
        throw out_of_range("percentage must be >= 0");
    }
    srand(time(NULL));

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            Tile t;
            int r = rand() % 100;

            if (r < nbWood) {
                t.setTileType(WOOD);   // % forêt
            }
            else if (r < nbMine + nbWood) {
                t.setTileType(STONE);  // % mine
            }
            else {
                t.setTileType(NONE);   // reste vide
            }

            grille[x + y * width] = t;
        }
    }
}


int Map::getHeight() const{
    return height;
}

void Map::setHeight(int value) {
    height = value;
}

int Map::getWidth() const{
    return width;
}


void Map::setWidth(int value) {
    width = value;
}


Tile Map::getTile(int x, int y) const{
    return grille[x+y*width];
}


void Map::setTile(int x, int y, Tile value) {
    grille[x+y*width] = value;
}


bool Map::checkPlacement(const Building& b) const {
    if (b.getX() < 0 || b.getX() >= width || b.getY() < 0 || b.getY() >= height) return false;

    const RessourceType tileType = getTile(b.getX(), b.getY()).getTileType();

    const ResidentialBuilding* rb = dynamic_cast<const ResidentialBuilding*>(&b);
    const ProductionBuilding* pb = dynamic_cast<const ProductionBuilding*>(&b);

    if (rb) {
        return tileType == NONE;
    }

    if (pb) {
        switch (pb->getType()) {
            case FARM:
                return tileType == NONE;

            case LUMBERMILL:
                return tileType == WOOD;

            case MINE:
                return tileType == STONE;

            default:
                return false;
        }
    }

    const StorageBuilding* sb = dynamic_cast<const StorageBuilding*>(&b);
    if (sb) {
        return tileType == NONE; // La grange se pose sur l'herbe (NONE)
    }

    return false;
}
