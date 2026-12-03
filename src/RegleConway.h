#ifndef REGLE_CONWAY_H
#define REGLE_CONWAY_H

#include "Regle.h"

// Regle classique du jeu de la vie de Conway.
class RegleConway : public Regle {
public:
    std::unique_ptr<EtatCellule> calculerEtat(
        const EtatCellule& etat, int nbVoisinesVivantes) const override;
};

#endif
