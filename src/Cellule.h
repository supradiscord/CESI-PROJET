#ifndef CELLULE_H
#define CELLULE_H

#include <memory>
#include "EtatCellule.h"
#include "Regle.h"

// Une cellule possede un etat courant et, pendant la mise a jour, un
// "prochain etat" calcule AVANT d'etre applique. C'est la mise a jour
// synchrone en deux phases : on calcule tout, puis on bascule tout.
class Cellule {
public:
    explicit Cellule(std::unique_ptr<EtatCellule> etat);

    bool estVivante() const;
    bool estObstacle() const;

    // Phase 1 : calcule le prochain etat via la regle, sans toucher l'etat courant.
    void preparerEtat(const Regle& regle, int nbVoisinesVivantes);

    // Phase 2 : bascule vers le prochain etat. Retourne true si l'etat a change.
    bool appliquerEtat();

private:
    std::unique_ptr<EtatCellule> etat;
    std::unique_ptr<EtatCellule> prochainEtat;
};

#endif