#include "Jeu.h"

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationMax)
    : grille(std::move(grille)), regle(std::move(regle)),
      iteration(0), iterationMax(iterationMax), stable(false) {}

void Jeu::iterer() {
    bool change = grille.calculerGenerationSuivante(*regle);
    stable = !change;
    ++iteration;
}

bool Jeu::estTermine() const {
    return stable || iteration >= iterationMax;
}

const Grille& Jeu::getGrille() const {
    return grille;
}

int Jeu::getIteration() const {
    return iteration;
}