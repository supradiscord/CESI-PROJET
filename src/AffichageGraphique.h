#ifndef AFFICHAGE_GRAPHIQUE_H
#define AFFICHAGE_GRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include "Affichage.h"
#include "Motifs.h"

// Fenetre SFML. Vitesse : + et - (pave numerique) ou fleches haut et bas.
// Touches 1, 2 et 3 : pose un motif sous le curseur de la souris.
class AffichageGraphique : public Affichage {
public:
    AffichageGraphique(int lignes, int colonnes, int tailleCellule);
    void afficher(const Grille& grille, int iteration) override;
    bool estActif() const override;
    void gererEvenements(Jeu& jeu) override;
    void attendre() override;
    void signalerFin(int iteration) override;

private:
    void dessinerCellule(int ligne, int colonne, sf::Color couleur);
    sf::Color couleurCellule(const Cellule& cellule) const;
    void gererTouche(sf::Keyboard::Key touche, Jeu& jeu);
    void poserMotif(Jeu& jeu, TypeMotif type);

    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;
};

#endif