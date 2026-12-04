#ifndef AFFICHAGE_GRAPHIQUE_H
#define AFFICHAGE_GRAPHIQUE_H

#include <SFML/Graphics.hpp>
#include "Affichage.h"

// Affiche la grille dans une fenetre SFML. Vitesse reglable (+ / -).
// Vivante = blanc, obstacle vivant = gris clair, obstacle mort = gris fonce.
// Touches 1/2/3 : pose un motif a l'emplacement du curseur de la souris.
class AffichageGraphique : public Affichage {
public:
    AffichageGraphique(int lignes, int colonnes, int tailleCellule);

    void afficher(const Grille& grille, int iteration) override;
    bool estOuverte() const;
    void gererEvenements();
    int getDelaiMs() const;
    // Renvoie le motif demande (1,2,3) et la case visee, puis se remet a 0.
    int recupererMotif(int& ligne, int& colonne);

private:
    void dessinerCellule(int ligne, int colonne, sf::Color couleur);
    sf::Color couleurCellule(const Cellule& cellule) const;
    void gererTouche(int code);
    void demanderMotif(int type);

    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;
    int motifDemande;
    int motifLigne;
    int motifColonne;
};

#endif