#ifndef ETAT_VIVANT_H
#define ETAT_VIVANT_H

#include "EtatCellule.h"

// Etat concret : cellule vivante.
class EtatVivant : public EtatCellule {
public:
    bool estVivante() const override;
    std::unique_ptr<EtatCellule> cloner() const override;
};

#endif
