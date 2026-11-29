#include <iostream>
#include <cassert>
#include "Game.h"

using namespace std;


void cli() {
    cout << "=== Initialisation de la partie ===" << endl;

    int width, height;
    float stonePercent, woodPercent;

    cout << "Largeur de la carte : ";
    cin >> width;

    cout << "Hauteur de la carte : ";
    cin >> height;

    cout << "Pourcentage de pierre (0-100) : ";
    cin >> stonePercent;

    cout << "Pourcentage de bois (0-100) : ";
    cin >> woodPercent;

    if (stonePercent + woodPercent > 100.0f) {
        cout << "Erreur : la somme des pourcentages dépasse 100% !" << endl;
        return;
    }

    Game game(width, height, stonePercent, woodPercent);

    bool end = false;

    cout << "=== Début de la simulation ===" << endl;

    while (!end) {
        game.displayState();
        game.displayWorld();

        cout << "Commandes disponibles :" << endl;
        cout << "  add      -> ajouter un bâtiment" << endl;
        cout << "  remove   -> supprimer un bâtiment" << endl;
        cout << "  quit     -> quitter" << endl;
        cout << "> ";

        string cmd;
        cin >> cmd;

        if (cmd == "add") {
            cout << "Quel type de bâtiment ?" << endl;
            cout << "  house        -> maison" << endl;
            cout << "  farm         -> ferme" << endl;
            cout << "  mine         -> mine" << endl;
            cout << "  lumbermill   -> scierie" << endl;
            cout << "> ";

            string type;
            cin >> type;

            int x, y;
            cout << "Position (x y) : ";
            cin >> x >> y;

            try {
                if (type == "house") {
                    game.addResidentialBuilding(
                        ResidentialBuilding(x, y, HOUSE, 1)
                    );
                    cout << "Maison ajoutée !" << endl;
                }

                else {
                    ProductionType pType;

                    if (type == "farm") {
                        pType = FARM;
                    } 
                    else if (type == "mine") {
                        pType = MINE;
                    } 
                    else if (type == "lumbermill") {
                        pType = LUMBERMILL;
                    }

                    else {
                        cout << "Type inconnu !" << endl;
                        continue;
                    }

                    cout << "Niveau du bâtiment : ";
                    int lvl;
                    cin >> lvl;

                    game.addProductionBuilding(
                        ProductionBuilding(x, y, pType, lvl)
                    );

                    cout << "Bâtiment de production ajouté !" << endl;
                }
            }
            catch (const exception& e) {
                cout << "Erreur : " << e.what() << endl;
            }
        }

        else if (cmd == "remove") {
            if (game.getVillage().size() > 0) {
                game.removeBuilding(0);
                cout << "Premier bâtiment supprimé..." << endl;
            } else {
                cout << "Aucun bâtiment !" << endl;
            }
        }
        
        else if (cmd == "quit") {
            end = true;
            cout << "Fin du jeu..." << endl;
            continue;
        } 
        
        else {
            cout << "Commande inconnue !" << endl;
        }

        game.update();
    }
}


int main() {
    cout << "-------------------------------------"  << endl;
    cout << "  TESTS — Game (simulation Eldoria)"       << endl;
    cout << "------------------------------------"  << endl;

    cli();

    return 0;
}
