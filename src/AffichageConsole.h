#ifndef AFFICHAGE_CONSOLE_H
#define AFFICHAGE_CONSOLE_H

#include "Affichage.h"

// Affiche la grille dans le terminal :
// '#' = vivante, '.' = morte, 'X' = obstacle.
class AffichageConsole : public Affichage {
public:
    void afficher(const Grille& grille, int iteration) override;

private:
    char symbolePour(const Cellule& cellule) const;
};

#endif