#ifndef REGLE_H
#define REGLE_H

#include <memory>
#include "EtatCellule.h"

// Classe abstraite : une regle calcule le prochain etat d'une cellule
// a partir de son etat courant et du nombre de voisines vivantes.
// Hierarchie independante : on pourra ajouter d'autres regles sans
// toucher au reste du code.
class Regle {
public:
    virtual ~Regle() = default;

    virtual std::unique_ptr<EtatCellule> calculerEtat(
        const EtatCellule& etat, int nbVoisinesVivantes) const = 0;
};

#endif
