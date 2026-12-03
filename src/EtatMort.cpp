#include "EtatMort.h"

bool EtatMort::estVivante() const {
    return false;
}

std::unique_ptr<EtatCellule> EtatMort::cloner() const {
    return std::make_unique<EtatMort>(*this);
}
