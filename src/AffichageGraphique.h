#ifndef AFFICHAGE_GRAPHIQUE_H
#define AFFICHAGE_GRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include "Affichage.h"

// Affiche la grille dans une fenetre SFML. La duree entre deux
// iterations est reglable avec les touches + et -.
class AffichageGraphique : public Affichage {
public:
    AffichageGraphique(int lignes, int colonnes, int tailleCellule);

    void afficher(const Grille& grille, int iteration) override;
    bool estOuverte() const;
    void gererEvenements();
    int getDelaiMs() const;

private:
    void dessinerCellule(int ligne, int colonne);

    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;
};

#endif