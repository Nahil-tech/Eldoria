#include <iostream>
#include <SDL2/SDL.h>
#include "Game.h"
#include "Viewer.h"
#include "storageBuilding.h"

using namespace std;

/**
 * @brief Énumération des modes d'interaction.
 * 0 : Rien / Inspection
 * 1-4 : Construction
 * 5 : Amélioration (Upgrade)
 */
enum ModeConstruction { 
    MODE_NORMAL = 0, 
    MODE_MAISON = 1, 
    MODE_FERME = 2, 
    MODE_MINE = 3, 
    MODE_SCIERIE = 4, 
    MODE_AMELIORER = 5,
    MODE_GRANGE = 6 
};

int main(int argc, char* argv[]) {
    cout << "-------------------------------------"  << endl;
    cout << "  LANCEMENT — Eldoria (GUI Edition)  "  << endl;
    cout << "-------------------------------------"  << endl;

    // --- INITIALISATION ---
    // Création du moteur de jeu (Carte 24x24)
    Game game(24, 24, 15, 10);
    
    // Création de la vue (la fenêtre de 1310x960)
    Viewer viewer;

    // Variables d'état pour l'interface
    bool quit = false;
    SDL_Event event;
    
    bool isBuildMenuOpen = false;       // État du menu déroulant
    ModeConstruction modeActuel = MODE_NORMAL; // Outil actuellement en main

    // Variables pour la vitesse du jeu (1 tour toutes les 3 secondes)
    const Uint32 MS_PAR_TOUR = 3000;
    Uint32 dernierTour = SDL_GetTicks();

    // Taille de base des cases (doit correspondre à Viewer.h)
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
            
            // Zoom et autres contrôles visuels
            viewer.handleDisplayEvent(event);

            // Raccourcis Clavier
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    modeActuel = MODE_NORMAL;
                    isBuildMenuOpen = false;
                    cout << "> Mode Normal" << endl;
                }
                // Raccourci pour recommencer si mort
                if (event.key.keysym.sym == SDLK_r && game.isGameOver()) {
                    game = Game(24, 24, 15, 10);
                    cout << "> Nouvelle partie !" << endl;
                }
            }

            // --- CLICS SOURIS (LOGIQUE GUI) ---
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int mx = event.button.x;
                int my = event.button.y;

                // A. Clic sur le BOUTON MARTEAU 
                // La fenêtre fait 1460px de large. Le marteau est à X: 1380 -> 1440.
                if (mx >= 1380 && mx <= 1440 && my >= 20 && my <= 80) {
                    isBuildMenuOpen = !isBuildMenuOpen;
                }
                
                // B. Clic à l'intérieur du MENU (si ouvert)
                else if (isBuildMenuOpen && mx >= 1370 && mx <= 1450) {
                    if      (my >= 100 && my < 160) { modeActuel = MODE_MAISON;   isBuildMenuOpen = false; }
                    else if (my >= 170 && my < 230) { modeActuel = MODE_FERME;    isBuildMenuOpen = false; }
                    else if (my >= 240 && my < 300) { modeActuel = MODE_MINE;     isBuildMenuOpen = false; }
                    else if (my >= 310 && my < 370) { modeActuel = MODE_SCIERIE;  isBuildMenuOpen = false; }
                    else if (my >= 380 && my < 440) { modeActuel = MODE_GRANGE;   isBuildMenuOpen = false; } // LA GRANGE
                    else if (my >= 450 && my < 510) { modeActuel = MODE_AMELIORER; isBuildMenuOpen = false; } // DECALE VERS LE BAS
                }
                
                // C. Clic sur la CARTE (Action de jeu)
                else {
                    // On convertit les pixels en coordonnées de grille
                    int gridX = mx / baseTileSize;
                    
                    // N'oublie pas d'enlever le décalage (mapOffsetY = 60) de la barre du haut !
                    int gridY = (my - 60) / baseTileSize; 

                    try {
                        if (modeActuel == MODE_AMELIORER) {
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
        if (maintenant - dernierTour >= MS_PAR_TOUR) {
            game.update();
            dernierTour = maintenant;
        }

        // --- 3. RENDU GRAPHIQUE ---
        // On passe les infos de l'UI à la fonction render
        viewer.render(game, isBuildMenuOpen, (int)modeActuel, 1);
        SDL_Delay(16); // ~60 FPS
    }

    return 0;
}