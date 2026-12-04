#include "AffichageConsole.h"
#include <iostream>

char AffichageConsole::symbolePour(const Cellule& cellule) const {
    if (cellule.estObstacle()) { return cellule.estVivante() ? 'X' : '+'; }
    return cellule.estVivante() ? '#' : '.';
}

void AffichageConsole::afficher(const Grille& grille, int iteration) {
    std::cout << "Iteration " << iteration << "\n";
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            std::cout << symbolePour(grille.getCellule(l, c));
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}