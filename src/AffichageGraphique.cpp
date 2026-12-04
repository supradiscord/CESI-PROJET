#include "AffichageGraphique.h"
#include <string>

AffichageGraphique::AffichageGraphique(int lignes, int colonnes, int tailleCellule)
    : fenetre(sf::VideoMode(colonnes * tailleCellule, lignes * tailleCellule),
              "Jeu de la vie"),
      tailleCellule(tailleCellule), delaiMs(100),
      motifDemande(0), motifLigne(0), motifColonne(0) {}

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
            if (cel.estObstacle() || cel.estVivante()) {
                dessinerCellule(l, c, couleurCellule(cel));
            }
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
            gererTouche(evenement.key.code);
        }
    }
}

int AffichageGraphique::getDelaiMs() const {
    return delaiMs;
}

void AffichageGraphique::gererTouche(int code) {
    if (code == sf::Keyboard::Add && delaiMs > 20) { delaiMs -= 20; }
    else if (code == sf::Keyboard::Subtract) { delaiMs += 20; }
    else if (code == sf::Keyboard::Num1) { demanderMotif(1); }
    else if (code == sf::Keyboard::Num2) { demanderMotif(2); }
    else if (code == sf::Keyboard::Num3) { demanderMotif(3); }
}

void AffichageGraphique::demanderMotif(int type) {
    sf::Vector2i pos = sf::Mouse::getPosition(fenetre);
    motifLigne = pos.y / tailleCellule;
    motifColonne = pos.x / tailleCellule;
    motifDemande = type;
}

int AffichageGraphique::recupererMotif(int& ligne, int& colonne) {
    ligne = motifLigne;
    colonne = motifColonne;
    int m = motifDemande;
    motifDemande = 0;
    return m;
}