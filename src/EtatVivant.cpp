#include "EtatVivant.h"

bool EtatVivant::estVivante() const {
    return true;
}

std::unique_ptr<EtatCellule> EtatVivant::cloner() const {
    return std::make_unique<EtatVivant>(*this);
}
