#include "Cellule.h"

Cellule::Cellule(std::unique_ptr<EtatCellule> etat)
    : etat(std::move(etat)) {}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

bool Cellule::estObstacle() const {
    return !etat->estModifiable();
}

void Cellule::preparerEtat(const Regle& regle, int nbVoisinesVivantes) {
    // Une cellule non modifiable (obstacle, bonus) garde son etat.
    if (!etat->estModifiable()) {
        prochainEtat = etat->cloner();
        return;
    }
    prochainEtat = regle.calculerEtat(*etat, nbVoisinesVivantes);
}

bool Cellule::appliquerEtat() {
    bool change = (etat->estVivante() != prochainEtat->estVivante());
    etat = std::move(prochainEtat);
    return change;
}

