#ifndef VIEWER_H
#define VIEWER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <map>
#include <deque>
#include <iostream>

#include "Game.h"
#include "Tile.h"

/**
 * @brief Tampon de flux qui redirige std::cout vers une file de messages affichable en jeu.
 *
 * LogBuffer hérite de std::streambuf et se branche sur std::cout dès sa construction.
 * Chaque ligne complète (terminée par '\\n') est stockée dans une deque bornée à
 * MAX_LINES entrées. Chaque entrée possède un compteur de vie décroissant et une
 * valeur d'alpha, permettant un effet de fondu sortant quand le message vieillit.
 *
 * Les séquences d'échappement ANSI éventuellement présentes dans les messages sont
 * supprimées avant stockage afin d'éviter des artefacts d'affichage.
 */
class LogBuffer : public std::streambuf {
public:
    /**
     * @brief Une entrée du journal d'affichage.
     */
    struct Entry {
        std::string text;     ///< Texte nettoyé des séquences ANSI.
        float       lifetime; ///< Nombre de ticks restants avant suppression.
        float       alpha;    ///< Opacité courante (0–255), décroît en fin de vie.
    };

    static constexpr int   MAX_LINES  = 8;     ///< Nombre maximum d'entrées simultanées.
    static constexpr float TOTAL_LIFE = 180.f; ///< Durée de vie totale d'une entrée (en ticks).
    static constexpr float FADE_START = 60.f;  ///< Seuil à partir duquel le fondu commence.

    /**
     * @brief Construit le LogBuffer et le branche sur std::cout.
     *
     * L'ancien streambuf de std::cout est sauvegardé pour être restauré à la destruction.
     */
    LogBuffer() {
        oldBuf = std::cout.rdbuf(this);
    }

    /**
     * @brief Restaure le streambuf original de std::cout.
     */
    ~LogBuffer() {
        std::cout.rdbuf(oldBuf);
    }

    /**
     * @brief Avance d'un tick : décrémente les durées de vie et supprime les entrées expirées.
     *
     * Doit être appelé une fois par frame. Lorsque la durée de vie d'une entrée passe
     * sous FADE_START, son alpha est recalculé linéairement de 255 à 0.
     */
    void tick() {
        for (auto& e : entries) {
            e.lifetime -= 1.f;
            if (e.lifetime < FADE_START)
                e.alpha = (e.lifetime / FADE_START) * 255.f;
        }
        while (!entries.empty() && entries.front().lifetime <= 0.f)
            entries.pop_front();
    }

    /**
     * @brief Retourne la liste courante des entrées de journal.
     * @return Référence constante vers la deque interne d'entrées.
     */
    const std::deque<Entry>& getEntries() const { return entries; }

protected:
    /**
     * @brief Traite un caractère individuel écrit sur le flux.
     * @param c Caractère reçu.
     * @return Le caractère traité, ou EOF en cas d'erreur.
     */
    int overflow(int c) override {
        if (c != EOF) {
            if (c == '\n') flush_line();
            else           current += static_cast<char>(c);
        }
        return c;
    }

    /**
     * @brief Traite un bloc de caractères écrits sur le flux.
     * @param s   Pointeur vers le bloc de données.
     * @param n   Nombre de caractères à traiter.
     * @return Nombre de caractères effectivement traités.
     */
    std::streamsize xsputn(const char* s, std::streamsize n) override {
        for (std::streamsize i = 0; i < n; ++i) {
            if (s[i] == '\n') flush_line();
            else              current += s[i];
        }
        return n;
    }

private:
    /**
     * @brief Finalise la ligne en cours, nettoie les séquences ANSI et l'ajoute à la deque.
     *
     * Si la deque est pleine (MAX_LINES), l'entrée la plus ancienne est supprimée.
     * Les lignes vides après nettoyage sont ignorées.
     */
    void flush_line() {
        std::string line = strip_ansi(current);
        current.clear();
        if (line.empty()) return;
        if (entries.size() >= MAX_LINES)
            entries.pop_front();
        entries.push_back({ line, TOTAL_LIFE, 255.f });
    }

    /**
     * @brief Supprime les séquences d'échappement ANSI d'une chaîne.
     * @param s Chaîne source pouvant contenir des séquences ESC[...m.
     * @return Chaîne nettoyée.
     */
    static std::string strip_ansi(const std::string& s) {
        std::string out;
        bool inEscape = false;
        for (char c : s) {
            if (c == '\033')  { inEscape = true;  continue; }
            if (inEscape)     { if (c == 'm') inEscape = false; continue; }
            out += c;
        }
        return out;
    }

    std::streambuf*   oldBuf;  ///< Streambuf original de std::cout, restauré à la destruction.
    std::string       current; ///< Ligne en cours d'accumulation entre deux '\\n'.
    std::deque<Entry> entries; ///< File des entrées visibles, bornée à MAX_LINES.
};


/**
 * @brief Composant de rendu graphique du jeu Eldoria, basé sur SDL2.
 *
 * Le Viewer est responsable de l'intégralité de l'affichage : initialisation de
 * la fenêtre SDL, chargement des textures organisées par saison, dessin de la carte,
 * des bâtiments et de l'interface utilisateur, et libération de toutes les ressources
 * à la destruction.
 *
 * Il ne modifie jamais l'état du jeu : toutes les données sont lues via des références
 * constantes passées à render(). Un LogBuffer membre capture std::cout pour afficher
 * les messages du moteur dans un panneau de log intégré.
 *
 * @note Nécessite SDL2, SDL2_ttf et SDL2_image.
 */
class Viewer {
    private:
        LogBuffer logBuffer; ///< Capture std::cout et alimente le panneau de log en jeu.

        SDL_Window*   window;    ///< Fenêtre SDL principale (1460 × 1020 px).
        SDL_Renderer* renderer;  ///< Renderer SDL2 accéléré matériellement.
        TTF_Font*     font;      ///< Police Arial 20 pt utilisée pour l'interface principale.
        TTF_Font*     smallFont; ///< Police Arial 13 pt utilisée pour le panneau de log.

        int   winHeight;            ///< Hauteur de la fenêtre en pixels.
        int   winWidth;             ///< Largeur de la fenêtre en pixels.
        float zoom         = 1.0f;  ///< Facteur de zoom courant appliqué à la carte.
        int   baseTileSize = 40;    ///< Taille de base d'une tuile en pixels (avant zoom).

        std::map<RessourceType, SDL_Texture*> tileTextures;    ///< Textures de tuiles — été.
        std::map<RessourceType, SDL_Texture*> springTextures;  ///< Textures de tuiles — printemps.
        std::map<RessourceType, SDL_Texture*> autumnTextures;  ///< Textures de tuiles — automne.
        std::map<RessourceType, SDL_Texture*> winterTextures;  ///< Textures de tuiles — hiver.

        std::map<std::string, SDL_Texture*> buildingTextures; ///< Sprites des bâtiments, indexés par nom.
        SDL_Texture* hammerTexture; ///< Overlay marteau affiché sur les bâtiments en construction.
        SDL_Texture* crossTexture;  ///< Overlay croix rouge affiché sur les bâtiments invalides.

        /**
         * @brief Charge une texture SDL depuis un fichier image.
         * @param path Chemin relatif vers le fichier image (PNG ou JPG).
         * @return Pointeur vers la texture chargée, ou nullptr si le chargement échoue.
         */
        SDL_Texture* loadTexture(const std::string& path);

        /**
         * @brief Rend une chaîne de caractères à l'écran avec la police principale.
         * @param text  Texte à afficher.
         * @param x     Coordonnée X du coin supérieur gauche en pixels.
         * @param y     Coordonnée Y du coin supérieur gauche en pixels.
         * @param color Couleur SDL du texte.
         */
        void renderText(const std::string& text, int x, int y, SDL_Color color);

        /**
         * @brief Dessine le panneau d'informations latéral droit.
         *
         * Affiche les statistiques de population, la production par tour,
         * le décompte des bâtiments et les coûts de construction.
         *
         * @param game Référence constante vers l'état courant du jeu.
         */
        void renderUI(const Game& game);

        /**
         * @brief Dessine le panneau de log dans le coin inférieur droit de l'interface.
         *
         * Les messages capturés par LogBuffer y sont affichés ligne par ligne,
         * tronqués à 54 caractères si nécessaire.
         */
        void renderLogPanel();

        /**
         * @brief Affiche l'écran de fin de partie (Game Over).
         *
         * Efface l'écran en noir et affiche le titre « GAME OVER » centré,
         * ainsi que les instructions pour rejouer ou quitter. Appelle SDL_RenderPresent.
         */
        void renderGameOver();

    public:
        /**
         * @brief Construit le Viewer : initialise SDL, charge toutes les textures et ouvre la fenêtre.
         *
         * Initialise SDL2 (VIDEO + EVENTS), SDL_image (PNG + JPG) et SDL_ttf.
         * Ouvre les deux polices Arial. Crée la fenêtre et le renderer. Charge les textures
         * pour les quatre saisons, les bâtiments et les icônes d'interface.
         * En cas d'échec critique (SDL, SDL_image, SDL_ttf), le programme se termine via exit(1).
         */
        Viewer();

        /**
         * @brief Détruit le Viewer : libère toutes les textures, les polices, le renderer et la fenêtre.
         *
         * Ferme également les sous-systèmes TTF, SDL_image et SDL.
         */
        ~Viewer();

        /**
         * @brief Traite les événements SDL liés à l'affichage (zoom).
         *
         * Doit être appelé pour chaque SDL_Event reçu dans la boucle principale.
         * - Touche T : zoom avant (× 1.1, borné à 10).
         * - Touche G : zoom arrière (÷ 1.1, borné à 0.1).
         *
         * @param event L'événement SDL à inspecter.
         */
        void handleDisplayEvent(const SDL_Event& event);

        std::map<std::string, SDL_Texture*> uiTextures; ///< Icônes d'interface (marteau, ressources, villageois…).

        /**
         * @brief Dessine une frame complète de l'état du jeu.
         *
         * Si le jeu est terminé, délègue à renderGameOver() et retourne immédiatement.
         * Sinon, effectue le rendu dans l'ordre suivant :
         *  -# Barre de ressources en haut de l'écran (population, nourriture, bois, pierre, saison).
         *  -# Terrain (tuiles) avec les textures correspondant à la saison courante.
         *  -# Bâtiments du village avec overlays de construction et d'invalidité.
         *  -# Panneau d'interface (renderUI) et panneau de log (renderLogPanel).
         *  -# Bouton marteau et menu de construction déroulant si ouvert.
         *
         * Appelle SDL_RenderPresent en fin de méthode.
         *
         * @param game           Référence constante vers l'état courant du jeu.
         * @param isBuildMenuOpen true si le menu de sélection de bâtiment est ouvert.
         * @param currentMode    Mode de construction actif (voir ModeConstruction dans viewerTest.cpp).
         * @param speedMode       Mode de vitesse actuel (0 = Pause, 1 = Normal, 2 = Rapide).
         */
        void render(const Game& game, bool isBuildMenuOpen, int currentMode, int speedMode);
        /**
         * @brief Retourne la taille effective d'une tuile après application du zoom.
         * @return baseTileSize × zoom, converti en entier.
         */
        int getCurrentTileSize() const { return static_cast<int>(baseTileSize * zoom); }

        /**
         * @brief Retourne le décalage vertical de la carte par rapport au haut de la fenêtre.
         * @return Hauteur fixe de la barre de ressources supérieure, soit 60 px.
         */
        int getMapOffsetY() const { return 60; }
};

#endif