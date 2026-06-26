#include "CorpsCeleste.h"

// Implémentation du constructeur
CorpsCeleste::CorpsCeleste(std::string n, float m, float r, sf::Color c, sf::Vector2f pos, sf::Vector2f vel)
    : nom(n), masse(m), rayon(r), position(pos), vitesse(vel) {
    shape.setRadius(rayon);
    shape.setFillColor(c);
    shape.setOrigin(rayon, rayon); // Centrer l'origine au milieu du cercle
    shape.setPosition(position);
}

CorpsCeleste::~CorpsCeleste() {}

// Affichage de base
void CorpsCeleste::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

// Calcul de l'accélération et mise à jour de la vitesse
void CorpsCeleste::applyForce(sf::Vector2f force) {
    sf::Vector2f acceleration = force / masse;
    vitesse += acceleration;
}

// Getters
sf::Vector2f CorpsCeleste::getPosition() const { return position; }
float CorpsCeleste::getMasse() const { return masse; }
std::string CorpsCeleste::getNom() const { return nom; }