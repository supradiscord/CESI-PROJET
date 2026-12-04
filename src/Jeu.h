#ifndef JEU_H
#define JEU_H

#include <memory>
#include "Grille.h"
#include "Motifs.h"
#include "Regle.h"

// Pilote la simulation : enchaine les generations et detecte la fin
// (grille stable ou nombre maximum d'iterations atteint).
class Jeu {
public:
    Jeu(Grille grille, std::unique_ptr<Regle> regle, int iterationMax);

    void iterer();
    bool estTermine() const;
    const Grille& getGrille() const;
    int getIteration() const;
    // Bonus : pose un motif et relance la simulation si elle etait stable.
    void insererMotif(TypeMotif type, int ligne, int colonne);

private:
    Grille grille;
    std::unique_ptr<Regle> regle;
    int iteration;
    int iterationMax;
    bool stable;
};

#endif