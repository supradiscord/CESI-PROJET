#ifndef ETAT_MORT_H
#define ETAT_MORT_H

#include "EtatCellule.h"

// Etat concret : cellule morte.
class EtatMort : public EtatCellule {
public:
    bool estVivante() const override;
    std::unique_ptr<EtatCellule> cloner() const override;
};

#endif
