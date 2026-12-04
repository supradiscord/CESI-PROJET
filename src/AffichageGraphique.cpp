#include "AffichageGraphique.h"
#include "Jeu.h"
#include <string>

AffichageGraphique::AffichageGraphique(int lignes, int colonnes, int tailleCellule)
    : fenetre(sf::VideoMode(colonnes * tailleCellule, lignes * tailleCellule),
              "Jeu de la vie"),
      tailleCellule(tailleCellule), delaiMs(100) {}

void AffichageGraphique::dessinerCellule(int ligne, int colonne, sf::Color couleur) {
    sf::RectangleShape cellule(sf::Vector2f(tailleCellule - 1.0f, tailleCellule - 1.0f));
    cellule.setFillColor(couleur);
    cellule.setPosition(colonne * tailleCellule, ligne * tailleCellule);
    fenetre.draw(cellule);
}

sf::Color AffichageGraphique::couleurCellule(const Cellule& cellule) const {
    if (cellule.estObstacle()) {
        return cellule.estVivante() ? sf::Color(170, 170, 170) : sf::Color(80, 80, 80);
    }
    return sf::Color::White;
}

void AffichageGraphique::afficher(const Grille& grille, int iteration) {
    fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(iteration));
    fenetre.clear(sf::Color::Black);
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            const Cellule& cel = grille.getCellule(l, c);
            if (cel.estObstacle() || cel.estVivante()) { dessinerCellule(l, c, couleurCellule(cel)); }
        }
    }
    fenetre.display();
}

bool AffichageGraphique::estActif() const { return fenetre.isOpen(); }

void AffichageGraphique::gererEvenements(Jeu& jeu) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) { fenetre.close(); }
        else if (evenement.type == sf::Event::KeyPressed) { gererTouche(evenement.key.code, jeu); }
    }
}

void AffichageGraphique::gererTouche(sf::Keyboard::Key touche, Jeu& jeu) {
    bool plusVite = touche == sf::Keyboard::Add || touche == sf::Keyboard::Up;
    bool moinsVite = touche == sf::Keyboard::Subtract || touche == sf::Keyboard::Down;
    if (plusVite && delaiMs > 20) { delaiMs -= 20; }
    else if (moinsVite) { delaiMs += 20; }
    else if (touche == sf::Keyboard::Num1) { poserMotif(jeu, TypeMotif::Planeur); }
    else if (touche == sf::Keyboard::Num2) { poserMotif(jeu, TypeMotif::Clignotant); }
    else if (touche == sf::Keyboard::Num3) { poserMotif(jeu, TypeMotif::Bloc); }
}

void AffichageGraphique::poserMotif(Jeu& jeu, TypeMotif type) {
    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);
    jeu.insererMotif(type, souris.y / tailleCellule, souris.x / tailleCellule);
    afficher(jeu.getGrille(), jeu.getIteration());
}

void AffichageGraphique::attendre() { sf::sleep(sf::milliseconds(delaiMs)); }

void AffichageGraphique::signalerFin(int iteration) {
    fenetre.setTitle("Jeu de la vie - termine a l'iteration " + std::to_string(iteration));
}