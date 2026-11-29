#include <iostream>
#include <SDL2/SDL.h>
#include "Game.h"
#include "Viewer.h"
#include "storageBuilding.h"

using namespace std;

/**
 * @brief Modes d'interaction disponibles pour le joueur dans l'interface graphique.
 *
 * Ces modes contrôlent l'action exécutée lorsque le joueur clique sur la carte.
 * Le mode actif est visualisé dans le menu de construction par un cadre vert
 * autour de l'icône correspondante.
 */
enum ModeConstruction {
    MODE_NORMAL    = 0, ///< Aucun outil sélectionné (inspection, pas d'action au clic).
    MODE_MAISON    = 1, ///< Placement d'un bâtiment résidentiel (maison).
    MODE_FERME     = 2, ///< Placement d'une ferme (production de nourriture).
    MODE_MINE      = 3, ///< Placement d'une mine (production de pierre).
    MODE_SCIERIE   = 4, ///< Placement d'une scierie (production de bois).
    MODE_AMELIORER = 5, ///< Amélioration du bâtiment présent sur la case cliquée.
    MODE_GRANGE    = 6, ///< Placement d'une grange (stockage de ressources).
    MODE_DESTROY   = 7  ///< Destruction d'un bâtiment ou récolte d'une ressource (bois/pierre).
};

/**
 * @brief Point d'entrée principal du jeu Eldoria.
 *
 * Instancie le moteur de jeu et le Viewer, puis orchestre la boucle principale SDL
 * jusqu'à la fermeture de la fenêtre.
 *
 * La boucle principale est découpée en trois phases :
 * -# Gestion des événements (SDL_PollEvent) : clavier et souris.
 * -# Mise à jour du jeu : le temps est contrôlé par le joueur (Pause, Normal, Rapide).
 * -# Rendu graphique : appel à Viewer::render(), limité à ~60 fps via SDL_Delay(16).
 *
 * @param argc Nombre d'arguments de la ligne de commande (non utilisé).
 * @param argv Tableau des arguments de la ligne de commande (non utilisé).
 * @return 0 à la fermeture normale de la fenêtre.
 */
int main(int argc, char* argv[]) {
    cout << "-------------------------------------"  << endl;
    cout << "  LANCEMENT — Eldoria (GUI Edition)  "  << endl;
    cout << "-------------------------------------"  << endl;

    // --- INITIALISATION ---
    Game game(24, 24, 15, 10);
    Viewer viewer;

    bool quit = false;
    SDL_Event event;

    bool isBuildMenuOpen = false;
    ModeConstruction modeActuel = MODE_NORMAL;

    // --- VARIABLES DE TEMPS ---
    int speedMode = 1;         // 0 = Pause, 1 = Normal, 2 = Rapide
    Uint32 normalSpeed = 3000; // 3 secondes par tour
    Uint32 fastSpeed   = 500;  // 0.5 seconde par tour
    Uint32 dernierTour = SDL_GetTicks();

    int baseTileSize = 40;

    cout << "--- COMMANDES ---" << endl;
    cout << "Cliquez sur le MARTEAU pour ouvrir le menu." << endl;
    cout << "Touche ECHAP : Annuler la selection actuelle." << endl;

    // ========================================================================
    // LA BOUCLE PRINCIPALE (GAME LOOP)
    // ========================================================================
    while (!quit) {

        // --- 1. GESTION DES ÉVÉNEMENTS ---
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) quit = true;

            viewer.handleDisplayEvent(event);

            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    modeActuel = MODE_NORMAL;
                    isBuildMenuOpen = false;
                    cout << "> Mode Normal" << endl;
                }
                if (event.key.keysym.sym == SDLK_r && game.isGameOver()) {
                    game = Game(24, 24, 15, 10);
                    cout << "> Nouvelle partie !" << endl;
                }
            }

            // --- CLICS SOURIS (LOGIQUE GUI) ---
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int mx = event.button.x;
                int my = event.button.y;

                // A. Boutons Interface Haut-Droite (basé sur 1460px de largeur)
                if (mx >= 1380 && mx <= 1440 && my >= 20 && my <= 80) {
                    isBuildMenuOpen = !isBuildMenuOpen; // Marteau
                }
                else if (mx >= 1310 && mx <= 1370 && my >= 20 && my <= 80) {
                    modeActuel = (modeActuel == MODE_DESTROY) ? MODE_NORMAL : MODE_DESTROY; // Détruire
                    isBuildMenuOpen = false;
                }
                else if (mx >= 1240 && mx <= 1300 && my >= 20 && my <= 80) {
                    speedMode = (speedMode == 2) ? 1 : 2; // Avance rapide
                }
                else if (mx >= 1170 && mx <= 1230 && my >= 20 && my <= 80) {
                    speedMode = (speedMode == 0) ? 1 : 0; // Pause
                }

                // B. Clic à l'intérieur du MENU (si ouvert)
                else if (isBuildMenuOpen && mx >= 1370 && mx <= 1450) {
                    if      (my >= 100 && my < 160) { modeActuel = MODE_MAISON;    isBuildMenuOpen = false; }
                    else if (my >= 170 && my < 230) { modeActuel = MODE_FERME;     isBuildMenuOpen = false; }
                    else if (my >= 240 && my < 300) { modeActuel = MODE_MINE;      isBuildMenuOpen = false; }
                    else if (my >= 310 && my < 370) { modeActuel = MODE_SCIERIE;   isBuildMenuOpen = false; }
                    else if (my >= 380 && my < 440) { modeActuel = MODE_GRANGE;    isBuildMenuOpen = false; }
                    else if (my >= 450 && my < 510) { modeActuel = MODE_AMELIORER; isBuildMenuOpen = false; }
                }

                // C. Clic sur la CARTE (Action de jeu)
                else {
                    int gridX = mx / baseTileSize;
                    int gridY = (my - 60) / baseTileSize;

                    try {
                        if (modeActuel == MODE_DESTROY) {
                            game.destroyAt(gridX, gridY);
                        }
                        else if (modeActuel == MODE_AMELIORER) {
                            game.upgradeBuildingAt(gridX, gridY);
                        }
                        else if (modeActuel == MODE_MAISON) {
                            game.addResidentialBuilding(ResidentialBuilding(gridX, gridY, HOUSE, 1));
                        }
                        else if (modeActuel == MODE_FERME) {
                            game.addProductionBuilding(ProductionBuilding(gridX, gridY, FARM, 1));
                        }
                        else if (modeActuel == MODE_MINE) {
                            game.addProductionBuilding(ProductionBuilding(gridX, gridY, MINE, 1));
                        }
                        else if (modeActuel == MODE_SCIERIE) {
                            game.addProductionBuilding(ProductionBuilding(gridX, gridY, LUMBERMILL, 1));
                        }
                        else if (modeActuel == MODE_GRANGE) {
                            game.addStorageBuilding(StorageBuilding(gridX, gridY));
                        }
                    } catch (const exception& e) {
                        cout << "/!\\ Action impossible : " << e.what() << endl;
                    }
                }
            }
        }

        // --- 2. MISE À JOUR DU JEU (TOURS) ---
        Uint32 maintenant = SDL_GetTicks();
        Uint32 delaiActuel = (speedMode == 2) ? fastSpeed : normalSpeed;

        // Le temps n'avance que si on n'est pas en pause !
        if (speedMode != 0 && (maintenant - dernierTour >= delaiActuel)) {
            game.update();
            dernierTour = maintenant;
        }

        // --- 3. RENDU GRAPHIQUE ---
        // On n'oublie pas de transmettre le speedMode au rendu pour que le bon bouton s'allume en vert
        viewer.render(game, isBuildMenuOpen, (int)modeActuel, speedMode);

        SDL_Delay(16); // ~60 FPS
    }

    return 0;
}