#include <iostream>
#include "Map.h"
using namespace std;


int test1() {
    cout<<"test 1"<<endl;
    cout<<"---------------------------------"<<endl;
    Map map;

    std::cout << "Taille de la map : " 
              << map.getHeight() << " x " 
              << map.getWidth() << std::endl;

    // Test : afficher quelques tiles
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            Tile t = map.getTile(x, y);
            std::cout << "(" << x << "," << y << ") ";
        }
        std::cout << std::endl;
    }

    /*
    // Test setTile
    Tile testTile(99, 99);
    map.setTile(2, 2, testTile);

    std::cout << "Tile (2,2) modifiée !" << std::endl;
    */
    
    return 0;
}

/*
void testCheckPlacement() {

    Map map(10, 10);

    Building house(HOUSE);
    Building farm(FARM);
    Building mine(MINE);
    Building lumber(LUMBERMILL);

    std::cout << "=== TEST checkPlacement ===" << std::endl;

    // TEST HOUSE
    std::cout << "HOUSE sur NONE : "
              << map.checkPlacement(house, NONE) << " (attendu: 1)" << std::endl;

    std::cout << "HOUSE sur WOOD : "
              << map.checkPlacement(house, WOOD) << " (attendu: 0)" << std::endl;

    // TEST FARM
    std::cout << "FARM sur NONE : "
              << map.checkPlacement(farm, NONE) << " (attendu: 1)" << std::endl;

    std::cout << "FARM sur STONE : "
              << map.checkPlacement(farm, STONE) << " (attendu: 0)" << std::endl;

    // TEST MINE
    std::cout << "MINE sur STONE : "
              << map.checkPlacement(mine, STONE) << " (attendu: 1)" << std::endl;

    std::cout << "MINE sur NONE : "
              << map.checkPlacement(mine, NONE) << " (attendu: 0)" << std::endl;

    // TEST LUMBERMILL
    std::cout << "LUMBERMILL sur WOOD : "
              << map.checkPlacement(lumber, WOOD) << " (attendu: 1)" << std::endl;

    std::cout << "LUMBERMILL sur STONE : "
              << map.checkPlacement(lumber, STONE) << " (attendu: 0)" << std::endl;

    std::cout << "===========================" << std::endl;
}

*/

int main() {
    Map m(10, 10, 15, 15);
  
    //testCheckPlacement();

    return 0;
}