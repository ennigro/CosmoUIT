#pragma once
#include <vector>
#include "CorpsCeleste.h"

// Gestionnaire principal de la physique et des objets
class SystemeSolaire {
private:
    std::vector<CorpsCeleste*> corps; // Collection de pointeurs (Polymorphisme)
    const float G = 0.5f;             // Constante gravitationnelle simulée

public:
    ~SystemeSolaire(); // Destructeur pour nettoyer la mémoire

    void ajouterCorps(CorpsCeleste* c);
    void updatePhysique(float dt);
    void afficherTout(sf::RenderWindow& window);
};