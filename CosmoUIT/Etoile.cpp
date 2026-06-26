#include "Etoile.h"

Etoile::Etoile(std::string n, float m, float r, sf::Color c, sf::Vector2f pos)
    : CorpsCeleste(n, m, r, c, pos, sf::Vector2f(0, 0)) { // Vitesse initiale nulle

    // Ajouter un effet visuel (contour lumineux)
    shape.setOutlineThickness(5);
    shape.setOutlineColor(sf::Color(255, 255, 0, 100)); // Jaune transparent
}

void Etoile::update(float dt) {
    // L'étoile reste statique au centre
    shape.setPosition(position);
}