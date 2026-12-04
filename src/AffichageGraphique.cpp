#include "AffichageGraphique.h"
#include <string>

AffichageGraphique::AffichageGraphique(int lignes, int colonnes, int tailleCellule)
    : fenetre(sf::VideoMode(colonnes * tailleCellule, lignes * tailleCellule),
              "Jeu de la vie"),
      tailleCellule(tailleCellule), delaiMs(100) {}

void AffichageGraphique::dessinerCellule(int ligne, int colonne) {
    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));
    cellule.setFillColor(sf::Color::White);
    cellule.setPosition(colonne * tailleCellule, ligne * tailleCellule);
    fenetre.draw(cellule);
}

void AffichageGraphique::afficher(const Grille& grille, int iteration) {
    fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(iteration));
    fenetre.clear(sf::Color::Black);
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (grille.getCellule(l, c).estVivante()) { dessinerCellule(l, c); }
        }
    }
    fenetre.display();
}

bool AffichageGraphique::estOuverte() const {
    return fenetre.isOpen();
}

void AffichageGraphique::gererEvenements() {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            if (evenement.key.code == sf::Keyboard::Add && delaiMs > 20) {
                delaiMs -= 20;
            } else if (evenement.key.code == sf::Keyboard::Subtract) {
                delaiMs += 20;
            }
        }
    }
}

int AffichageGraphique::getDelaiMs() const {
    return delaiMs;
}