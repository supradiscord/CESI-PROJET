#ifndef ETAT_OBSTACLE_H
#define ETAT_OBSTACLE_H

#include "EtatCellule.h"

// Etat concret : obstacle. Une cellule obstacle ne change JAMAIS d'etat,
// mais elle possede un etat fige : vivant ou mort (cf. enonce).
class EtatObstacle : public EtatCellule {
public:
    explicit EtatObstacle(bool vivant);
    bool estVivante() const override;
    bool estModifiable() const override;
    std::unique_ptr<EtatCellule> cloner() const override;

private:
    bool vivant;
};

#endif