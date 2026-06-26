#include "SimulationApp.h"
#include "Etoile.h"
#include "Planete.h"

SimulationApp::SimulationApp()
    : window(sf::VideoMode(1600, 900), "Projet 07: CosmoUIT - Simulateur Solaire") {
    window.setFramerateLimit(60); // 60 images par seconde
    initialiserScene();
}

void SimulationApp::initialiserScene() {
    sf::Vector2f centre(800, 450); // Centre de la fenêtre

    // 1. Création du Soleil
    systeme.ajouterCorps(new Etoile("Soleil", 10000.0f, 40.0f, sf::Color::Yellow, centre));

    // 2. Création de la Terre
    // Vitesse tangentielle (0, 4.5) pour créer l'orbite
    systeme.ajouterCorps(new Planete("Terre", 100.0f, 15.0f, sf::Color::Blue,
        centre + sf::Vector2f(250, 0), sf::Vector2f(0, 4.5f)));

    // 3. Création de Mars
    systeme.ajouterCorps(new Planete("Mars", 80.0f, 12.0f, sf::Color::Red,
        centre + sf::Vector2f(380, 0), sf::Vector2f(0, 3.8f)));

    // 4. Création de Jupiter
    systeme.ajouterCorps(new Planete("Jupiter", 300.0f, 25.0f, sf::Color(200, 150, 100),
        centre + sf::Vector2f(600, 0), sf::Vector2f(0, 3.0f)));
}

void SimulationApp::run() {
    while (window.isOpen()) {
        traiterEvenements();
        miseAJour();
        affichage();
    }
}

void SimulationApp::traiterEvenements() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            window.close();
    }
}

void SimulationApp::miseAJour() {
    systeme.updatePhysique(0.5f); // Delta time simulé
}

void SimulationApp::affichage() {
    window.clear(sf::Color::Black); // Fond noir (espace)
    systeme.afficherTout(window);
    window.display();
}