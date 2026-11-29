/**
 * @file Village.h
 * @brief Déclaration de la classe Village.
 */

#ifndef VILLAGE_H
#define VILLAGE_H

#include <vector>
#include <memory>
#include "Building.h"
#include "ProductionBuilding.h"
#include "ResidentialBuilding.h"

/**
 * @class Village
 * @brief Gère l'ensemble des bâtiments construits sur la carte.
 *
 * La classe Village est la propriétaire exclusive de tous les bâtiments via des 
 * pointeurs intelligents (std::unique_ptr). Elle fournit des méthodes pour ajouter, 
 * supprimer, compter et filtrer les bâtiments selon leur type 
 * (Résidentiel, Production, Stockage, etc.).
 */
class Village {
    private:
        /// Liste des bâtiments appartenant au village.
        std::vector<std::unique_ptr<Building>> buildings;

    public:
        /**
         * @brief Surcharge de l'opérateur [] pour accéder à un bâtiment via son index.
         * @param i L'index du bâtiment dans la liste.
         * @return Un pointeur brut vers le bâtiment.
         */
        Building* operator[](size_t i);

        /**
         * @brief Surcharge de l'opérateur [] (version constante).
         * @param i L'index du bâtiment dans la liste.
         * @return Un pointeur brut constant vers le bâtiment.
         */
        const Building* operator[](size_t i) const;

        /**
         * @brief Retourne le nombre total de bâtiments construits dans le village.
         * @return La taille du vecteur de bâtiments.
         */
        size_t size() const;

        /**
         * @brief Ajoute un bâtiment (déjà instancié via unique_ptr) au village.
         * @param building Pointeur unique vers le nouveau bâtiment.
         */
        void addBuilding(std::unique_ptr<Building> building);

        /**
         * @brief Ajoute un bâtiment d'un type spécifique (méthode template).
         * @tparam T Le type du bâtiment (ex: StorageBuilding).
         * @param building L'instance du bâtiment à copier et ajouter.
         * @return Un pointeur brut vers le bâtiment fraîchement ajouté.
         */
        template <typename T>
        T* addBuildingType(const T& building);

        /**
         * @brief Ajoute un bâtiment résidentiel au village.
         * @param building Le bâtiment résidentiel à copier et ajouter.
         * @return Un pointeur brut vers le bâtiment ajouté.
         */
        ResidentialBuilding* addBuilding(const ResidentialBuilding& building);

        /**
         * @brief Ajoute un bâtiment de production au village.
         * @param building Le bâtiment de production à copier et ajouter.
         * @return Un pointeur brut vers le bâtiment ajouté.
         */
        ProductionBuilding* addBuilding(const ProductionBuilding& building);

        /**
         * @brief Supprime un bâtiment spécifique via son pointeur.
         * @param building Pointeur vers le bâtiment à supprimer.
         */
        void removeBuilding(Building* building);

        /**
         * @brief Supprime un bâtiment via son index dans la liste.
         * @param i Index du bâtiment à supprimer.
         */
        void removeBuilding(int i);

        /**
         * @brief Affiche les informations de tous les bâtiments (utile pour la console).
         */
        void displayInformations() const;

        /**
         * @brief Compte le nombre de bâtiments d'un type spécifique.
         * @tparam T Le type de bâtiment à compter (ex: StorageBuilding).
         * @return Le nombre de bâtiments correspondants.
         */
        template <typename T>
        int getNumberBuildingType() const;
        
        /**
         * @brief Retourne le nombre total de bâtiments résidentiels.
         * @return Le nombre de ResidentialBuilding.
         */
        int getNumberResidentialBuilding() const;

        /**
         * @brief Retourne le nombre total de bâtiments de production.
         * @return Le nombre de ProductionBuilding.
         */
        int getNumberProductionBuilding() const;

        /**
         * @brief Récupère une liste de pointeurs vers tous les bâtiments d'un type T.
         * @tparam T Le type de bâtiment ciblé.
         * @return Un vecteur contenant des pointeurs constants vers ces bâtiments.
         */
        template <typename T>
        std::vector<const T*> getBuildingsTypeList() const;

        /**
         * @brief Récupère la liste de tous les bâtiments de production.
         * @return Un vecteur de pointeurs constants vers les ProductionBuilding.
         */
        std::vector<const ProductionBuilding*> getProductionBuildings() const;

        /**
         * @brief Récupère la liste de tous les bâtiments résidentiels.
         * @return Un vecteur de pointeurs constants vers les ResidentialBuilding.
         */
        std::vector<const ResidentialBuilding*> getResidentialBuildings() const;
};

#include "Village.tpp"

#endif