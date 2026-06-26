#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Classe abstraite de base représentant un objet céleste générique
class CorpsCeleste {
protected:
    sf::Vector2f position;
    sf::Vector2f vitesse;
    float masse;
    float rayon;
    std::string nom;
    sf::CircleShape shape;

public:
    // Constructeur
    CorpsCeleste(std::string n, float m, float r, sf::Color c, sf::Vector2f pos, sf::Vector2f vel);

    // Destructeur virtuel (important pour le polymorphisme)
    virtual ~CorpsCeleste();

    // Méthodes virtuelles pures (doivent être implémentées par les enfants)
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window);

    // Méthode physique : Appliquer une force (F = m * a)
    void applyForce(sf::Vector2f force);

    // Accesseurs (Getters)
    sf::Vector2f getPosition() const;
    float getMasse() const;
    std::string getNom() const;
};
