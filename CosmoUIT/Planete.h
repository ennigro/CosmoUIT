#pragma once
#include "CorpsCeleste.h"
#include <vector>

// Classe représentant une planète avec une orbite visible
class Planete : public CorpsCeleste {
private:
    std::vector<sf::Vertex> trace; // Historique des positions pour dessiner l'orbite

public:
    Planete(std::string n, float m, float r, sf::Color c, sf::Vector2f pos, sf::Vector2f vel);

    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};