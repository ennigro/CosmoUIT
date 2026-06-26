#include "Planete.h"

Planete::Planete(std::string n, float m, float r, sf::Color c, sf::Vector2f pos, sf::Vector2f vel)
    : CorpsCeleste(n, m, r, c, pos, vel) {
}

void Planete::update(float dt) {
    // Mise à jour de la position selon la vitesse
    position += vitesse * dt;
    shape.setPosition(position);

    // Ajouter la position actuelle à la trace (orbite)
    // Couleur blanche semi-transparente
    trace.push_back(sf::Vertex(position, sf::Color(255, 255, 255, 100)));

    // Limiter la taille de la trace pour éviter de surcharger la mémoire
    if (trace.size() > 1000) {
        trace.erase(trace.begin());
    }
}

void Planete::draw(sf::RenderWindow& window) {
    // Dessiner la trace d'abord (derrière la planète)
    if (!trace.empty()) {
        window.draw(&trace[0], trace.size(), sf::LinesStrip);
    }
    // Dessiner la planète ensuite
    window.draw(shape);
}