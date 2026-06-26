#include "SystemeSolaire.h"
#include <cmath>

SystemeSolaire::~SystemeSolaire() {
    // Libération de la mémoire allouée dynamiquement
    for (auto* c : corps) {
        delete c;
    }
    corps.clear();
}

void SystemeSolaire::ajouterCorps(CorpsCeleste* c) {
    corps.push_back(c);
}

void SystemeSolaire::updatePhysique(float dt) {
    // Calcul des interactions gravitationnelles (N-Body Simulation)
    for (size_t i = 0; i < corps.size(); ++i) {
        for (size_t j = 0; j < corps.size(); ++j) {
            if (i != j) {
                sf::Vector2f direction = corps[j]->getPosition() - corps[i]->getPosition();
                float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

                // Éviter les calculs extrêmes si les objets sont trop proches
                if (distance > 10.0f) {
                    sf::Vector2f dirNorm = direction / distance;
                    // Loi de Newton : F = G * m1 * m2 / r^2
                    float forceMag = (G * corps[i]->getMasse() * corps[j]->getMasse()) / (distance * distance);

                    sf::Vector2f force = dirNorm * forceMag;
                    corps[i]->applyForce(force);
                }
            }
        }
    }

    // Mise à jour individuelle après calcul des forces
    for (auto* c : corps) {
        c->update(dt);
    }
}

void SystemeSolaire::afficherTout(sf::RenderWindow& window) {
    for (auto* c : corps) {
        c->draw(window);
    }
}