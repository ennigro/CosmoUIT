#pragma once
#include <SFML/Graphics.hpp>
#include "SystemeSolaire.h"

// Classe principale qui gère la fenêtre et la boucle de jeu
class SimulationApp {
private:
    sf::RenderWindow window;
    SystemeSolaire systeme;

    void initialiserScene();
    void traiterEvenements();
    void miseAJour();
    void affichage();

public:
    SimulationApp();
    void run();
};