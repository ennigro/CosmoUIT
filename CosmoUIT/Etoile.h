#pragma once
#include "CorpsCeleste.h"

// Classe représentant une étoile (ex: Soleil)
class Etoile : public CorpsCeleste {
public:
    Etoile(std::string n, float m, float r, sf::Color c, sf::Vector2f pos);

    // Mise à jour spécifique pour l'étoile
    void update(float dt) override;
};
