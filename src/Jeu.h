#ifndef JEU_H
#define JEU_H

#include <memory>
#include "Grille.h"
#include "Regle.h"

// Le jeu pilote la simulation : il fait evoluer la grille generation
// apres generation, et sait quand s'arreter (grille stable, ou nombre
// maximum d'iterations atteint).
class Jeu {
public:
    Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationMax);

    void iterer();
    bool estTermine() const;
    const Grille& getGrille() const;
    Grille& getGrilleModifiable() { return grille; }
    void reactiver() { stable = false; }
    int getIteration() const;

private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int iteration;
    int iterationMax;
    bool stable;
};

#endif