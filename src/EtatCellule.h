#ifndef ETAT_CELLULE_H
#define ETAT_CELLULE_H

#include <memory>

// Etat d'une cellule (classe abstraite).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    virtual bool estVivante() const = 0;
    // Copie de l'etat sans connaitre son type exact.
    virtual std::unique_ptr<EtatCellule> cloner() const = 0;
    // Faux pour un obstacle : son etat ne change jamais.
    virtual bool estModifiable() const;
};

#endif
