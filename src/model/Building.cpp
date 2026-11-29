#include "Building.h"

using namespace std;

int Building::validateLevel(int lvl) {
    if (lvl <= 0)
        throw invalid_argument("level must be > 0");
    return lvl;
}

Building::Building(int posX, int posY, int lvl)
    : x(posX), y(posY), level(validateLevel(lvl)),
      constructionTimeLeft(CONSTRUCTION_TIME_PER_LEVEL * lvl),
      valid(true)
{
}

Building::Building(int posX, int posY): Building(posX, posY, 1)
{
}

int Building::getX() const {
    return x;
}

int Building::getY() const {
    return y;
}

int Building::getLevel() const {
    return level;
}

void Building::setLevel(int value) {
    level = validateLevel(value);
}

void Building::upgrade() {
    level++;
}

bool Building::isUnderConstruction() const {
    return constructionTimeLeft > 0.0f;
}

bool Building::tickConstruction(float deltaTime) {
    if (constructionTimeLeft <= 0.0f)
        return false;

    constructionTimeLeft -= deltaTime;
    if (constructionTimeLeft <= 0.0f) {
        constructionTimeLeft = 0.0f;
        return true;
    }
    return false;
}

float Building::getConstructionTimeLeft() const {
    return constructionTimeLeft;
}

bool Building::isValid() const {
    return valid;
}

void Building::setValid(bool value) {
    valid = value;
}

void Building::displayInformations() const {
    cout << "Affichage informations batiment :" << endl;
    cout << "   - Niveau : " << level << endl;
    if (isUnderConstruction())
        cout << "   - En construction : " << constructionTimeLeft << "s restantes" << endl;
    else if (!valid)
        cout << "   - Statut : DESACTIVE (manque de travailleurs)" << endl;
    else
        cout << "   - Statut : Operationnel" << endl;
}

void Building::testRegressions() {
    cout << "=== Test de régression de la classe Building ===" << endl;

    Building b1(5, 10, 3);
    assert(b1.getLevel() == 3);

    Building b2(7, 2);
    assert(b2.getLevel() == 1);

    cout << "   - constructeurs passés avec succès !" << endl;

    b1.setLevel(10);
    assert(b1.getLevel() == 10);

    bool exceptionThrown = false;
    try {
        b1.setLevel(0);
    } catch (const invalid_argument&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);

    cout << "   - setLevel et getLevel passés avec succès !" << endl;

    int prevLevel = b2.getLevel();
    b2.upgrade();
    assert(b2.getLevel() == prevLevel + 1);

    cout << "   - upgrade() passé avec succès !" << endl;

    assert(b1.isValid() == true);
    b1.setValid(false);
    assert(b1.isValid() == false);
    b1.setValid(true);
    assert(b1.isValid() == true);

    cout << "   - isValid/setValid passés avec succès !" << endl;

    cout << "   - affichage des informations (test visuel) :" << endl;
    b1.displayInformations();
    b2.displayInformations();

    cout << "=== Tous les tests de régression réussis ===" << endl;
}