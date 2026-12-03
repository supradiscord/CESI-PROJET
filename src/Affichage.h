#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "Grille.h"

// Interface d'affichage : decouple la presentation du metier (SOLID).
// Permet d'avoir un affichage console ET un affichage graphique (SFML)
// sans que le jeu ne sache lequel est utilise.
class Affichage {
public:
    virtual ~Affichage() = default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
};

#endif