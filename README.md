# 🌌 CosmoUIT — Simulateur du Système Solaire

<div align="center">

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.x-8CC445?style=for-the-badge&logo=sfml&logoColor=white)
![OOP](https://img.shields.io/badge/Paradigme-POO-blueviolet?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=for-the-badge)

**Simulation physique 2D d'un système solaire avec gravité newtonienne, rendu graphique temps réel et tracé d'orbites.**

[Fonctionnalités](#-fonctionnalités) • [Architecture](#-architecture) • [Installation](#-installation) • [Concepts](#-concepts-oop)

</div>

---

##  Aperçu

CosmoUIT est un simulateur astronomique développé en **C++ avec SFML**, mettant en œuvre les principes de la **Programmation Orientée Objet** à travers la modélisation de corps célestes soumis à la gravitation newtonienne.

Le projet simule en temps réel les orbites du Soleil, de la Terre, de Mars et de Jupiter, avec tracé des trajectoires et calcul des forces gravitationnelles entre tous les corps (simulation N-Body).

---

##  Fonctionnalités

| Fonctionnalité | Description |
|---|---|
| 🌞 **Étoile statique** | Le Soleil reste au centre, avec un halo lumineux jaune |
| 🌍 **Planètes en orbite** | Terre, Mars, Jupiter en mouvement orbital réaliste |
| 🪐 **Tracé d'orbite** | Historique des 1000 dernières positions tracées en blanc |
| ⚡ **Simulation N-Body** | Toutes les paires de corps s'influencent mutuellement |
|  **60 FPS** | Rendu fluide à 60 images par seconde |
| ⌨️ **Contrôle clavier** | `Échap` pour quitter, `✕` pour fermer la fenêtre |

---

##  Architecture

Le projet repose sur une hiérarchie de classes claire appliquant les 4 piliers de la POO :

```
CorpsCeleste  (Classe abstraite)
├── Etoile    (Corps fixe, halo lumineux)
└── Planete   (Corps en mouvement, trace d'orbite)

SystemeSolaire  (Gestionnaire physique, collection polymorphe)
SimulationApp   (Boucle de jeu, fenêtre SFML)
```

### Diagramme de classes simplifié

```
┌─────────────────────────────────────┐
│         CorpsCeleste  (abstract)    │
│─────────────────────────────────────│
│ # position   : sf::Vector2f         │
│ # vitesse    : sf::Vector2f         │
│ # masse      : float                │
│ # rayon      : float                │
│ # nom        : string               │
│ # shape      : sf::CircleShape      │
│─────────────────────────────────────│
│ + applyForce(force) : void          │
│ + update(dt) : void  [pure virtual] │
│ + draw(window) : void [virtual]     │
│ + getPosition(), getMasse(), ...    │
└───────────────┬─────────────────────┘
                │
     ┌──────────┴──────────┐
     │                     │
┌────▼──────┐        ┌─────▼────────────────┐
│  Etoile   │        │       Planete         │
│───────────│        │──────────────────────│
│ (statique)│        │ - trace: vector<Vertex│
│ halo jaune│        │ Historique 1000 pts  │
└───────────┘        └──────────────────────┘
```

---

## 📁 Structure des fichiers

```
CosmoUIT/
├── CosmoUIT.cpp          # Point d'entrée (main)
│
├── CorpsCeleste.h/.cpp   # Classe abstraite de base
├── Etoile.h/.cpp         # Classe dérivée : étoile fixe
├── Planete.h/.cpp        # Classe dérivée : planète avec orbite
├── SystemeSolaire.h/.cpp # Simulation N-Body + rendu
├── SimulationApp.h/.cpp  # Fenêtre SFML + boucle de jeu
│
└── CosmoUIT.vcxproj      # Projet Visual Studio 2022
```

---

##  Concepts OOP

Ce projet démontre les **4 piliers de la POO** :

### 1.  Encapsulation
```cpp
class CorpsCeleste {
protected:                    // Attributs protégés
    sf::Vector2f position;
    float masse;
public:
    float getMasse() const;   // Accès contrôlé via getters
};
```

### 2.  Héritage
```cpp
class Etoile : public CorpsCeleste { ... };
class Planete : public CorpsCeleste { ... };
```

### 3.  Polymorphisme
```cpp
// SystemeSolaire stocke des pointeurs vers la classe de base
std::vector<CorpsCeleste*> corps;

// Chaque corps appelle SA propre version de update() et draw()
for (auto* c : corps) {
    c->update(dt);   // dispatch dynamique
    c->draw(window);
}
```

### 4.  Abstraction
```cpp
// Méthode virtuelle pure : oblige les classes filles à implémenter update()
virtual void update(float dt) = 0;
```

---

##  Physique

### Loi de Newton (gravitation universelle)
```
F = G × m₁ × m₂ / r²
```

Implémentée dans `SystemeSolaire::updatePhysique()` :
- Calcul vectoriel de la direction entre chaque paire de corps
- Application de la force via `applyForce()` → met à jour la vitesse
- Seuil de distance `> 10.0f` pour éviter les singularités

### Paramètres initiaux

| Corps   | Masse  | Rayon | Position (offset) | Vitesse tangentielle |
|---------|--------|-------|--------------------|----------------------|
| Soleil  | 10 000 | 40 px | Centre (800, 450)  | (0, 0) — fixe        |
| Terre   | 100    | 15 px | +250 px en X       | (0, 4.5)             |
| Mars    | 80     | 12 px | +380 px en X       | (0, 3.8)             |
| Jupiter | 300    | 25 px | +600 px en X       | (0, 3.0)             |

---

##  Installation

### Prérequis

- **Windows** (projet Visual Studio 2022)
- **SFML 2.x** — [Télécharger ici](https://www.sfml-dev.org/download.php)
- **Visual Studio 2022** (Community Edition ou supérieur)

### Étapes

1. **Cloner le dépôt**
   ```bash
   git clone https://github.com/VOTRE_USERNAME/CosmoUIT.git
   cd CosmoUIT
   ```

2. **Configurer SFML**
   - Télécharger SFML 2.x (version Visual C++ 17 64-bit)
   - Extraire et noter le chemin (ex: `C:\SFML\`)

3. **Ouvrir dans Visual Studio**
   - Ouvrir `CosmoUIT.sln`
   - Dans les propriétés du projet → C/C++ → Répertoires Include : ajouter `C:\SFML\include`
   - Dans Éditeur de liens → Répertoires de bibliothèques : ajouter `C:\SFML\lib`

4. **Build & Run**
   - Sélectionner la configuration `Debug x64`
   - `Ctrl+F5` pour compiler et lancer

> 💡 Les DLLs SFML (`sfml-graphics-2.dll`, etc.) sont incluses dans le projet pour faciliter l'exécution.

---

---

##  Contribuer

Les contributions sont les bienvenues !

1. Fork le projet
2. Créer une branche (`git checkout -b feature/nouvelle-planete`)
3. Commiter les changements (`git commit -m 'Ajout de Saturne avec anneaux'`)
4. Push la branche (`git push origin feature/nouvelle-planete`)
5. Ouvrir une Pull Request

### Idées d'amélioration
- [ ] Ajouter d'autres planètes du système solaire
- [ ] Lunes en orbite autour des planètes
- [ ] Affichage du nom des corps célestes à l'écran
- [ ] Contrôle de la vitesse de simulation (pause, accélération)
- [ ] Ceinture d'astéroïdes générée procéduralement

---

## 📄 Licence

Ce projet est sous licence **MIT** — voir le fichier [LICENSE](LICENSE) pour plus de détails.

---

## 👤 Auteur

Développé dans le cadre d'un projet universitaire en **C++ / SFML**.


---