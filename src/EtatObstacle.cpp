#include "EtatObstacle.h"

EtatObstacle::EtatObstacle(bool vivant) : vivant(vivant) {}

bool EtatObstacle::estVivante() const { return vivant; }

bool EtatObstacle::estModifiable() const { return false; }

std::unique_ptr<EtatCellule> EtatObstacle::cloner() const {
    return std::make_unique<EtatObstacle>(*this);
}