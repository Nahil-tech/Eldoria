# Eldoria — Village Builder

> Un jeu de construction de village médiéval 2D en temps réel, développé en C++ avec SDL2.

Projet réalisé en **deuxième année de licence informatique (L2, 2025-2026)** à l'Université Claude Bernard Lyon 1, dans le cadre de l'UE *Conception et développement d'applications*, par **Nahil Azrar** et **Ayoub Mahjoub**.

## Aperçu

| Printemps | Automne | Hiver |
|---|---|---|
| ![Printemps](docs/captures/printemps.png) | ![Automne](docs/captures/automne.png) | ![Hiver](docs/captures/hiver.png) |

## Auteurs et répartition du travail

| Auteur | Contribution |
|---|---|
| **Nahil Azrar** | Majorité du code du jeu |
| **Ayoub Mahjoub** | Interface graphique SDL2 (`Viewer`) et une partie du développement, notamment les dernières fonctionnalités |

Le [cahier des charges](docs/cahier_des_charges.pdf) (UML, diagramme de Gantt) détaille la conception du projet.

---

## Description

Eldoria est un jeu sandbox de type city-builder se déroulant dans un univers médiéval fantastique. Le joueur développe un village sur une carte de **50×50 tuiles** en exploitant les ressources naturelles, en construisant des bâtiments et en gérant sa population.

Il n'y a pas de condition de victoire : l'objectif est de faire prospérer son village indéfiniment. En revanche, la partie est perdue si la population meurt de faim et tombe à 0 après 10 tours.

---

## Fonctionnalités

- **Carte procédurale** de 50×50 tuiles avec différents types de terrain
- **Cycle des saisons** (Printemps → Été → Automne → Hiver) affectant la production
- **Système de ressources** : bois, pierre et nourriture
- **Bâtiments construisables** :
  - Maison (résidentiel) — génère de la population
  - Ferme — produit de la nourriture
  - Scierie — produit du bois (+20% en automne)
  - Mine — produit de la pierre
  - Grange — augmente la capacité de stockage
- **Système de population** : travailleurs et sans-emploi
- **Construction progressive** avec temps de construction par niveau
- **Amélioration des bâtiments** (système de niveaux)
- **Condition de défaite** : game over si la population meurt de faim
- **Interface graphique** SDL2 avec textures saisonnières et HUD

---

## Structure du projet

```
eldoria/
├── src/
│   ├── main.cpp                    # Point d'entrée
│   ├── model/                      # Modèles de données
│   │   ├── Building.cpp/h          # Classe de base des bâtiments
│   │   ├── ProductionBuilding.cpp/h# Bâtiments de production
│   │   ├── ResidentialBuilding.cpp/h# Bâtiments résidentiels
│   │   ├── storageBuilding.h       # Bâtiments de stockage
│   │   ├── Village.cpp/h           # Conteneur des bâtiments
│   │   ├── Map.cpp/h               # Carte du monde
│   │   ├── Tile.cpp/h              # Tuile individuelle
│   │   └── types/                  # Énumérations
│   │       ├── RessourceType.h     # FOOD, WOOD, STONE
│   │       ├── ProductionType.h    # FARM, MINE, LUMBERMILL
│   │       ├── ResidentialType.h   # HOUSE
│   │       ├── FoodType.h          # CORN
│   │       └── Season.h            # SPRING, SUMMER, AUTUMN, WINTER
│   ├── controller/                 # Logique de jeu
│   │   ├── Game.cpp/h              # Boucle principale et orchestration
│   │   ├── RessourceManager.cpp/h  # Gestion bois et pierre
│   │   ├── FoodManager.cpp/h       # Gestion de la nourriture
│   │   └── PopulationManager.cpp/h # Gestion de la population
│   ├── view/
│   │   └── Viewer.cpp/h            # Rendu SDL2 et interface utilisateur
│   ├── assets/                     # Textures et polices
│   └── test/                       # Tests unitaires
│       ├── buildingTest.cpp
│       ├── gameTest.cpp
│       ├── mapTest.cpp
│       ├── productionBuildingTest.cpp
│       ├── ressourceManagerTest.cpp
│       ├── viewerTest.cpp
│       └── villageTest.cpp
├── build/                          # Dossier de compilation (généré)
├── doc/
│   └── doxyfile                    # Configuration Doxygen
└── CMakeLists.txt
```

---

## Architecture

Le projet suit le patron **MVC (Modèle-Vue-Contrôleur)** :

| Couche | Rôle |
|---|---|
| **Model** | Données pures : `Building`, `Village`, `Map`, `Tile` |
| **Controller** | Logique métier : `Game`, `RessourceManager`, `FoodManager`, `PopulationManager` |
| **View** | Rendu graphique SDL2 : `Viewer` |

La classe `Game` est le chef d'orchestre : elle avance la simulation tour par tour via `update()`, gère le cycle des saisons (30 tours par saison, 120 tours par cycle complet) et coordonne tous les sous-systèmes.

---

## Prérequis

- **CMake** ≥ 3.10
- **Compilateur C++17** (GCC, Clang, MSVC)
- **SDL2**
- **SDL2_image**
- **SDL2_ttf**

### Installation des dépendances (Ubuntu/Debian)

```bash
sudo apt install cmake libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

### Installation des dépendances (macOS avec Homebrew)

```bash
brew install cmake sdl2 sdl2_image sdl2_ttf
```

---

## Compilation

### 1. Configurer le projet

```bash
cmake -B build
```

### 2. Compiler le jeu

```bash
cmake --build build
```

Les exécutables sont générés dans le dossier `build/` :

| Exécutable | Description |
|---|---|
| `build/eldoria` | Jeu principal |
| `build/gameTest` | Tests de la classe Game |
| `build/villageTest` | Tests du Village |
| `build/mapTest` | Tests de la Map |
| `build/buildingTest` | Tests des Building |
| `build/ressourceManagerTest` | Tests du RessourceManager |
| `build/viewerTest` | Tests du Viewer |
| `build/productionBuildingTest` | Tests des ProductionBuilding |

---

## Lancer le jeu

```bash
./build/eldoria
```

---

## Lancer les tests

```bash
./build/gameTest
./build/villageTest
./build/mapTest
# ... etc.
```

---

## Mécaniques de jeu

### Ressources

| Ressource | Producteur | Stock initial | Stockage de base |
|---|---|---|---|
| Bois | Scierie | — | 150 |
| Pierre | Mine | — | 150 |
| Nourriture | Ferme | — | Géré par FoodManager |

La capacité de stockage augmente grâce aux **granges** (StorageBuilding).

### Saisons

Un cycle complet dure **120 tours** (30 tours par saison) :

| Saison | Tours | Effet |
|---|---|---|
| Printemps | 0–29 | Production normale |
| Été | 30–59 | +50% de production de nourriture |
| Automne | 60–89 | +20% de production de bois (scieries) |
| Hiver | 90–119 | Effets négatifs sur la nourriture |

### Population

- Les **maisons** génèrent des **sans-emploi**
- Les **bâtiments de production** convertissent des sans-emploi en **travailleurs**
- Si la nourriture vient à manquer, la population diminue
- **Condition de défaite** : `isGameOver()` détecte le cas où toute la population est morte

### Construction

- Chaque bâtiment a un temps de construction proportionnel à son niveau (`5.0f × niveau`)
- Un bâtiment en construction ne produit pas de ressources
- Les bâtiments peuvent être **améliorés** (upgrade) pour augmenter leur production

---

## Documentation

La documentation du code source est générée avec **Doxygen** :

```bash
doxygen doc/doxyfile
```

---

## Licence

Projet académique — tous droits réservés.