#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

#include "Viewer.h"
#include "Game.h"
#include "Season.h"
#include "storageBuilding.h"

using namespace std;

// CONSTRUCTEUR & UTILITAIRES D'INITIALISATION

SDL_Texture* Viewer::loadTexture(const std::string& path) {
    SDL_Texture* newTexture = IMG_LoadTexture(renderer, path.c_str());
    if (newTexture == nullptr) {
        cerr << "Impossible de charger l'image : " << path << " -> " << IMG_GetError() << endl;
    }
    return newTexture;
}

Viewer::Viewer() : renderer(nullptr), font(nullptr), smallFont(nullptr), winHeight(1020), winWidth(1460), hammerTexture(nullptr), crossTexture(nullptr) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        cerr << "Impossible d'initaliser SDL !" << endl;
        exit(1);
    }

    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG; 
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        cerr << "Erreur SDL_image Init : " << IMG_GetError() << endl;
        exit(1);
    }

    if (TTF_Init() == -1) {
        cerr << "Erreur TTF_Init : " << TTF_GetError() << endl;
        exit(1);
    }

    font = TTF_OpenFont("src/assets/arial.TTF", 20);
    if (!font) cerr << "Attention : Police arial.ttf non trouvee." << endl;
    
    smallFont = TTF_OpenFont("src/assets/arial.TTF", 13);
    if (!smallFont) cerr << "Attention : smallFont arial.ttf non trouvee." << endl;

    window   = SDL_CreateWindow("Eldoria - Village Builder", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, winWidth, winHeight, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    tileTextures[NONE]  = loadTexture("src/assets/grass.png");
    tileTextures[WOOD]  = loadTexture("src/assets/tree.png");
    tileTextures[STONE] = loadTexture("src/assets/Rock Pile.png");

    springTextures[NONE]  = loadTexture("src/assets/grass_spring.jpg");
    springTextures[WOOD]  = loadTexture("src/assets/tree_spring.png");
    springTextures[STONE] = loadTexture("src/assets/Rock Pile.png");

    autumnTextures[NONE]  = loadTexture("src/assets/grass_automn.jpg");
    autumnTextures[WOOD]  = loadTexture("src/assets/tree_automn.png");
    autumnTextures[STONE] = loadTexture("src/assets/Rock Pile.png");

    winterTextures[NONE]  = loadTexture("src/assets/grass_winter.jpg");
    winterTextures[WOOD]  = loadTexture("src/assets/tree_winter.png");
    winterTextures[STONE] = loadTexture("src/assets/rock_snow.png");

    buildingTextures["house"]      = loadTexture("src/assets/house.png");
    buildingTextures["farm"]       = loadTexture("src/assets/farm.png");
    buildingTextures["mine"]       = loadTexture("src/assets/mine.png");
    buildingTextures["lumbermill"] = loadTexture("src/assets/lumbermill.png");
    buildingTextures["barn"]       = loadTexture("src/assets/barn.png");

    uiTextures["hammer"]        = loadTexture("src/assets/hammer.png");
    uiTextures["upgrade"]       = loadTexture("src/assets/upgrade.png");
    uiTextures["icon_villager"] = loadTexture("src/assets/villager.png");
    uiTextures["icon_food"]     = loadTexture("src/assets/food.png");
    uiTextures["icon_wood"]     = loadTexture("src/assets/wood.png");
    uiTextures["icon_stone"]    = loadTexture("src/assets/stone.png");

    uiTextures["destroy"]     = loadTexture("src/assets/destroy.png");
    uiTextures["pause"]       = loadTexture("src/assets/pause.png");
    uiTextures["fastforward"] = loadTexture("src/assets/fastforward.png");

    hammerTexture = loadTexture("src/assets/hammer_overlay.png");
    crossTexture  = loadTexture("src/assets/cross_overlay.png");
}

Viewer::~Viewer() {
    for (auto const& [type, tex] : tileTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    for (auto const& [type, tex] : springTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    for (auto const& [type, tex] : autumnTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    for (auto const& [type, tex] : winterTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    for (auto const& [name, tex] : buildingTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    for (auto const& [name, tex] : uiTextures) {
        if (tex) SDL_DestroyTexture(tex);
    }
    
    if (hammerTexture) SDL_DestroyTexture(hammerTexture);
    if (crossTexture)  SDL_DestroyTexture(crossTexture);

    if (font)      TTF_CloseFont(font);
    if (smallFont) TTF_CloseFont(smallFont);
    if (renderer)  SDL_DestroyRenderer(renderer);
    if (window)    SDL_DestroyWindow(window);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}

// GESTION DES ÉVÉNEMENTS

void Viewer::handleDisplayEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_t) {
            zoom *= 1.1f;
            if (zoom < 0.1f) zoom = 0.1f;
        }
        if (event.key.keysym.sym == SDLK_g) {
            zoom /= 1.1f;
            if (zoom > 10.f) zoom = 10.f;
        }
    }
}

// FONCTIONS DE DESSIN

void Viewer::renderText(const string& message, int x, int y, SDL_Color color) {
    if (!font) return;

    SDL_Surface* surface = TTF_RenderText_Solid(font, message.c_str(), color);
    if (!surface) return;

    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = { x, y, surface->w, surface->h };
    SDL_RenderCopy(renderer, textTexture, NULL, &rect);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(textTexture);
}

void Viewer::renderGameOver() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (!font) {
        SDL_RenderPresent(renderer);
        return;
    }

    TTF_Font* bigFont = TTF_OpenFont("src/assets/arial.TTF", 80);
    if (bigFont) {
        SDL_Color red = {200, 30, 30, 255};
        SDL_Surface* surf = TTF_RenderText_Solid(bigFont, "GAME OVER", red);
        if (surf) {
            SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
            SDL_Rect rect = { (winWidth - surf->w) / 2, (winHeight - surf->h) / 2 - 60, surf->w, surf->h };
            SDL_RenderCopy(renderer, tex, NULL, &rect);
            SDL_FreeSurface(surf);
            SDL_DestroyTexture(tex);
        }
        TTF_CloseFont(bigFont);
    }

    SDL_Color white = {200, 200, 200, 255};
    SDL_Surface* surf2 = TTF_RenderText_Solid(font, "Votre population est tombee a zero.", white);
    if (surf2) {
        SDL_Texture* tex2 = SDL_CreateTextureFromSurface(renderer, surf2);
        SDL_Rect rect2 = { (winWidth - surf2->w) / 2, (winHeight - surf2->h) / 2 + 60, surf2->w, surf2->h };
        SDL_RenderCopy(renderer, tex2, NULL, &rect2);
        SDL_FreeSurface(surf2);
        SDL_DestroyTexture(tex2);
    }

    SDL_Surface* surf3 = TTF_RenderText_Solid(font, "Appuyez sur [R] pour rejouer  |  [Echap] pour quitter.", white);
    if (surf3) {
        SDL_Texture* tex3 = SDL_CreateTextureFromSurface(renderer, surf3);
        SDL_Rect rect3 = { (winWidth - surf3->w) / 2, (winHeight - surf3->h) / 2 + 100, surf3->w, surf3->h };
        SDL_RenderCopy(renderer, tex3, NULL, &rect3);
        SDL_FreeSurface(surf3);
        SDL_DestroyTexture(tex3);
    }

    SDL_RenderPresent(renderer);
}

void Viewer::renderUI(const Game& game) {
    int panelWidth = 500;
    SDL_Rect panelRect = { winWidth - panelWidth, 0, panelWidth, winHeight };
    SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
    SDL_RenderFillRect(renderer, &panelRect);

    SDL_Color textColor = { 255, 255, 255, 255 };
    int startX = winWidth - panelWidth + 20;
    int startY = 100;
    int espacement = 30;

    // --- EN-TETE ---
    renderText("--- ELDORIA ---", startX, startY, textColor);
    startY += espacement;
    renderText("Tour actuel : " + to_string(game.getTurn()), startX, startY, textColor);
    startY += espacement * 2;

    // --- POPULATION ---
    const PopulationManager& pop = game.getPopulationSystem();
    renderText("POPULATION", startX, startY, textColor);
    startY += espacement;
    renderText("Total : " + to_string(pop.getTotalPopulationNumber()), startX, startY, textColor);
    startY += espacement;
    renderText("Travailleurs : " + to_string(pop.getWorkersNumber()), startX, startY, textColor);
    startY += espacement;
    renderText("Sans emploi : " + to_string(pop.getJoblessNumber()), startX, startY, textColor);
    startY += espacement * 2;

    // --- PRODUCTION / TOUR ---
    const RessourceManager& res = game.getRessourceSystem();
    SDL_Color sectionColor = { 200, 200, 100, 255 };
    renderText("PRODUCTION / TOUR", startX, startY, sectionColor);
    startY += espacement;

    int prodNourriture = 0;
    const Village& townForFood = game.getVillage();
    for (size_t i = 0; i < townForFood.size(); i++) {
        if (auto pb = dynamic_cast<const ProductionBuilding*>(townForFood[i])) {
            if (pb->getType() == FARM && !pb->isUnderConstruction() && pb->isValid()) {
                prodNourriture += pb->getProduction();
            }
        }
    }

    renderText("  Nourriture : " + to_string(prodNourriture) + " /tour", startX, startY, textColor);
    startY += espacement;
    renderText("  Bois       : " + to_string(res.getTotalProductionForResource(WOOD)) + " /tour", startX, startY, textColor);
    startY += espacement;
    renderText("  Pierre     : " + to_string(res.getTotalProductionForResource(STONE)) + " /tour", startX, startY, textColor);
    startY += espacement * 2;

    // --- BATIMENTS ---
    const Village& town = game.getVillage();
    renderText("BATIMENTS", startX, startY, textColor);
    startY += espacement;
    renderText("Total : " + to_string(town.size()), startX, startY, textColor);
    startY += espacement;
    renderText("Residentiels : " + to_string(town.getNumberResidentialBuilding()), startX, startY, textColor);
    startY += espacement;
    renderText("Production : " + to_string(town.getNumberProductionBuilding()), startX, startY, textColor);
    startY += espacement * 2;

    startY += espacement;
    
    // --- COUTS DE CONSTRUCTION ---
    SDL_Color costColor = { 150, 210, 255, 255 };
    renderText("COUTS DE CONSTRUCTION", startX, startY, costColor);
    startY += espacement;

    int colNom       = startX + 10;
    int colBoisTxt   = startX + 180;
    int colBoisIco   = colBoisTxt + 55;
    int colPierreTxt = colBoisIco + 40;
    int colPierreIco = colPierreTxt + 55;
    
    int tailleIcone = 22; 
    int offsetIconY = -2;

    // 1. Maison 
    renderText("Maison", colNom, startY, textColor);
    renderText("10", colBoisTxt, startY, textColor);
    if (uiTextures["icon_wood"]) { SDL_Rect r = { colBoisIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r); }
    renderText("5", colPierreTxt, startY, textColor);
    if (uiTextures["icon_stone"]) { SDL_Rect r = { colPierreIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r); }
    startY += espacement;

    // 2. Ferme 
    renderText("Ferme", colNom, startY, textColor);
    renderText("5", colBoisTxt, startY, textColor);
    if (uiTextures["icon_wood"]) { SDL_Rect r = { colBoisIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r); }
    renderText("5", colPierreTxt, startY, textColor);
    if (uiTextures["icon_stone"]) { SDL_Rect r = { colPierreIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r); }
    startY += espacement;

    // 3. Mine 
    renderText("Mine", colNom, startY, textColor);
    renderText("10", colBoisTxt, startY, textColor);
    if (uiTextures["icon_wood"]) { SDL_Rect r = { colBoisIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r); }
    renderText("15", colPierreTxt, startY, textColor);
    if (uiTextures["icon_stone"]) { SDL_Rect r = { colPierreIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r); }
    startY += espacement;

    // 4. Scierie 
    renderText("Scierie", colNom, startY, textColor);
    renderText("10", colBoisTxt, startY, textColor);
    if (uiTextures["icon_wood"]) { SDL_Rect r = { colBoisIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r); }
    renderText("10", colPierreTxt, startY, textColor);
    if (uiTextures["icon_stone"]) { SDL_Rect r = { colPierreIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r); }
    startY += espacement;

    // 5. Grange 
    renderText("Grange", colNom, startY, textColor);
    renderText("25", colBoisTxt, startY, textColor);
    if (uiTextures["icon_wood"]) { SDL_Rect r = { colBoisIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r); }
    renderText("20", colPierreTxt, startY, textColor);
    if (uiTextures["icon_stone"]) { SDL_Rect r = { colPierreIco, startY + offsetIconY, tailleIcone, tailleIcone }; SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r); }
    startY += espacement;
}

void Viewer::renderLogPanel() {
    if (!smallFont) return;

    const auto& entries = logBuffer.getEntries();

    const int UI_W      = 500;
    const int PANEL_W   = UI_W - 16;
    const int PANEL_H   = 150;
    const int MARGIN    = 8;
    const int PADDING   = 8;
    const int LINE_H    = 17;
    const int MAX_CHARS = 54;

    int panelX = winWidth - UI_W + MARGIN;
    int panelY = winHeight - PANEL_H - MARGIN;

    SDL_Rect bg = { panelX, panelY, PANEL_W, PANEL_H };
    SDL_SetRenderDrawColor(renderer, 10, 12, 10, 255);
    SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, 40, 160, 40, 255);
    SDL_RenderDrawRect(renderer, &bg);

    SDL_Color titleColor = { 40, 200, 40, 255 };
    SDL_Surface* titleSurf = TTF_RenderText_Solid(smallFont, "[ LOG ]", titleColor);
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(renderer, titleSurf);
        SDL_Rect titleRect = { panelX + PADDING, panelY + 4, titleSurf->w, titleSurf->h };
        SDL_RenderCopy(renderer, titleTex, nullptr, &titleRect);
        SDL_FreeSurface(titleSurf);
        SDL_DestroyTexture(titleTex);
    }

    const int TEXT_START_Y = panelY + 22;
    int maxLines = (PANEL_H - 22 - PADDING) / LINE_H;

    int start = 0;
    if ((int)entries.size() > maxLines)
        start = (int)entries.size() - maxLines;

    SDL_Color textColor = { 180, 255, 180, 255 };
    int ty = TEXT_START_Y + PADDING;

    for (int i = start; i < (int)entries.size(); i++) {
        std::string msg = "> " + entries[i].text;
        if ((int)msg.size() > MAX_CHARS)
            msg = msg.substr(0, MAX_CHARS - 3) + "...";

        SDL_Surface* surf = TTF_RenderText_Solid(smallFont, msg.c_str(), textColor);
        if (surf) {
            SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
            SDL_Rect r = { panelX + PADDING, ty, surf->w, surf->h };
            SDL_RenderCopy(renderer, tex, nullptr, &r);
            SDL_FreeSurface(surf);
            SDL_DestroyTexture(tex);
        }
        ty += LINE_H;
    }
}

void Viewer::render(const Game& game, bool isBuildMenuOpen, int currentMode, int speedMode) {
    if (game.isGameOver()) {
        renderGameOver();
        return;
    }

    int currentTileSize = baseTileSize * zoom;
    const int mapOffsetY = 60;

    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_RenderClear(renderer);

    // ==========================================
    // 0. BARRE DE RESSOURCES EN HAUT
    // ==========================================
    SDL_Rect topBar = { 0, 0, winWidth - 500, mapOffsetY };
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderFillRect(renderer, &topBar);

    const RessourceManager& resTop = game.getRessourceSystem();
    const FoodManager& foodTop     = game.getFoodSystem();
    const PopulationManager& popTop = game.getPopulationSystem();

    SDL_Color barWhite  = { 255, 255, 255, 255 };
    SDL_Color barYellow = { 255, 220,  60, 255 };
    SDL_Color barGreen  = {  80, 200,  80, 255 };
    SDL_Color barGray   = { 180, 180, 180, 255 };

    int iconY = 15;
    int textY = 20;
    int iconSize = 30;

    // --- POPULATION ---
    if (uiTextures["icon_villager"]) {
        SDL_Rect r = { 20, iconY, iconSize, iconSize };
        SDL_RenderCopy(renderer, uiTextures["icon_villager"], NULL, &r);
    }
    renderText(to_string(popTop.getTotalPopulationNumber()), 60, textY, barWhite);

    // --- NOURRITURE ---
    if (uiTextures["icon_food"]) {
        SDL_Rect r = { 140, iconY, iconSize, iconSize };
        SDL_RenderCopy(renderer, uiTextures["icon_food"], NULL, &r);
    }
    renderText(to_string(foodTop.getTotalFood()), 180, textY, barGreen);

    // --- BOIS ---
    if (uiTextures["icon_wood"]) {
        SDL_Rect r = { 260, iconY, iconSize, iconSize };
        SDL_RenderCopy(renderer, uiTextures["icon_wood"], NULL, &r);
    }
    renderText(to_string((int)resTop.getTotalStockForResource(WOOD)) + " / " + to_string(resTop.getMaxCapacity()), 300, textY, barYellow);

    // --- PIERRE ---
    if (uiTextures["icon_stone"]) {
        SDL_Rect r = { 480, iconY, iconSize, iconSize };
        SDL_RenderCopy(renderer, uiTextures["icon_stone"], NULL, &r);
    }
    renderText(to_string((int)resTop.getTotalStockForResource(STONE)) + " / " + to_string(resTop.getMaxCapacity()), 520, textY, barWhite);

    // --- SAISON ---
    renderText(seasonName(game.getCurrentSeason()), 700, textY, barGray);
    
    // 1. DESSINER LE TERRAIN
    Season saison = game.getCurrentSeason();
    std::map<RessourceType, SDL_Texture*>* currentTextures;

    if (saison == SPRING) {
        currentTextures = &springTextures;
    } else if (saison == SUMMER) {
        currentTextures = &tileTextures;
    } else if (saison == AUTUMN) {
        currentTextures = &autumnTextures;
    } else {
        currentTextures = &winterTextures;
    }

    const Map& gameMap = game.getmap();
    for (int y = 0; y < gameMap.getHeight(); y++) {
        for (int x = 0; x < gameMap.getWidth(); x++) {

            RessourceType tType = gameMap.getTile(x, y).getTileType();
            SDL_Rect rect = { x * currentTileSize, mapOffsetY + y * currentTileSize, currentTileSize, currentTileSize };

            if ((*currentTextures)[NONE]) {
                SDL_RenderCopy(renderer, (*currentTextures)[NONE], NULL, &rect);
            }

            if (tType != NONE && (*currentTextures)[tType]) {
                SDL_RenderCopy(renderer, (*currentTextures)[tType], NULL, &rect);
            }
        }
    }

    // 2. DESSINER LES BATIMENTS
    const Village& town = game.getVillage();
    for (size_t i = 0; i < town.size(); i++) {
        const Building* b = town[i];
        SDL_Rect rect = { b->getX() * currentTileSize, mapOffsetY + b->getY() * currentTileSize, currentTileSize, currentTileSize };

        SDL_Texture* texToDraw = nullptr;

        if (dynamic_cast<const ResidentialBuilding*>(b)) {
            texToDraw = buildingTextures["house"];
        } else if (auto pb = dynamic_cast<const ProductionBuilding*>(b)) {
            switch (pb->getType()) {
                case FARM:       texToDraw = buildingTextures["farm"];       break;
                case MINE:       texToDraw = buildingTextures["mine"];       break;
                case LUMBERMILL: texToDraw = buildingTextures["lumbermill"]; break;
            }
        }
        else if (dynamic_cast<const StorageBuilding*>(b)) {
            texToDraw = buildingTextures["barn"];
        }

        if (texToDraw) {
            SDL_RenderCopy(renderer, texToDraw, NULL, &rect);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
            SDL_RenderFillRect(renderer, &rect);
        }

        if (b->isUnderConstruction() && hammerTexture) {
            SDL_RenderCopy(renderer, hammerTexture, NULL, &rect);
        }

        if (!b->isUnderConstruction() && !b->isValid() && crossTexture) {
            SDL_RenderCopy(renderer, crossTexture, NULL, &rect);
        }
        for (const auto& d : game.getActiveDestructions()) {
            SDL_Rect r = { d.x * currentTileSize, mapOffsetY + d.y * currentTileSize, currentTileSize, currentTileSize };
            if (uiTextures["destroy"]) SDL_RenderCopy(renderer, uiTextures["destroy"], NULL, &r);
        }
    }

    // 3. INTERFACE ET AFFICHAGE
    renderUI(game);
    renderLogPanel();

    SDL_Rect hammerBtn = { winWidth - 80, 20, 60, 60 };
    SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
    SDL_RenderFillRect(renderer, &hammerBtn);
    if (uiTextures["hammer"]) SDL_RenderCopy(renderer, uiTextures["hammer"], NULL, &hammerBtn);

    SDL_Rect destroyBtn = { winWidth - 150, 20, 60, 60 };
    SDL_RenderFillRect(renderer, &destroyBtn);
    if (uiTextures["destroy"]) SDL_RenderCopy(renderer, uiTextures["destroy"], NULL, &destroyBtn);

    SDL_Rect ffBtn = { winWidth - 220, 20, 60, 60 };
    SDL_RenderFillRect(renderer, &ffBtn);
    if (uiTextures["fastforward"]) SDL_RenderCopy(renderer, uiTextures["fastforward"], NULL, &ffBtn);
    
    SDL_Rect pauseBtn = { winWidth - 290, 20, 60, 60 };
    SDL_RenderFillRect(renderer, &pauseBtn);
    if (uiTextures["pause"]) SDL_RenderCopy(renderer, uiTextures["pause"], NULL, &pauseBtn);

    if (currentMode == 7) { 
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &destroyBtn);
    }
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    if (speedMode == 0) SDL_RenderDrawRect(renderer, &pauseBtn);
    if (speedMode == 2) SDL_RenderDrawRect(renderer, &ffBtn);

    if (isBuildMenuOpen) {
        SDL_Rect menuBg = { winWidth - 90, 90, 80, 430 };
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 200); 
        SDL_RenderFillRect(renderer, &menuBg);

        SDL_Rect btnHouse   = { winWidth - 80, 100, 60, 60 };
        SDL_Rect btnFarm    = { winWidth - 80, 170, 60, 60 };
        SDL_Rect btnMine    = { winWidth - 80, 240, 60, 60 };
        SDL_Rect btnLumber  = { winWidth - 80, 310, 60, 60 };
        SDL_Rect btnBarn    = { winWidth - 80, 380, 60, 60 }; 
        SDL_Rect btnUpgrade = { winWidth - 80, 450, 60, 60 }; 

        if (buildingTextures["house"])      SDL_RenderCopy(renderer, buildingTextures["house"], NULL, &btnHouse);
        if (buildingTextures["farm"])       SDL_RenderCopy(renderer, buildingTextures["farm"], NULL, &btnFarm);
        if (buildingTextures["mine"])       SDL_RenderCopy(renderer, buildingTextures["mine"], NULL, &btnMine);
        if (buildingTextures["lumbermill"]) SDL_RenderCopy(renderer, buildingTextures["lumbermill"], NULL, &btnLumber);
        if (buildingTextures["barn"])       SDL_RenderCopy(renderer, buildingTextures["barn"], NULL, &btnBarn);
        if (uiTextures["upgrade"])          SDL_RenderCopy(renderer, uiTextures["upgrade"], NULL, &btnUpgrade);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        if (currentMode == 1) SDL_RenderDrawRect(renderer, &btnHouse);
        if (currentMode == 2) SDL_RenderDrawRect(renderer, &btnFarm);
        if (currentMode == 3) SDL_RenderDrawRect(renderer, &btnMine);
        if (currentMode == 4) SDL_RenderDrawRect(renderer, &btnLumber);
        if (currentMode == 6) SDL_RenderDrawRect(renderer, &btnBarn);
        if (currentMode == 5) SDL_RenderDrawRect(renderer, &btnUpgrade);
    }

    SDL_RenderPresent(renderer); 
}