#include "AffichageConsole.h"
#include <iostream>

void AffichageConsole::afficher(const Grille& grille, int iteration) {
    std::cout << "Iteration " << iteration << "\n";
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            std::cout << (grille.getCellule(l, c).estVivante() ? '#' : '.');
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}