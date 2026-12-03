#ifndef ETAT_CELLULE_H
#define ETAT_CELLULE_H

#include <memory>

// Classe abstraite : represente l'etat d'une cellule.
// Le polymorphisme permet de traiter EtatVivant, EtatMort, etc.
// de maniere uniforme a travers un pointeur EtatCellule*.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    // La cellule est-elle vivante dans cet etat ? (defini dans les classes filles)
    virtual bool estVivante() const = 0;

    // Duplique l'etat : indispensable car on manipule des pointeurs polymorphes.
    virtual std::unique_ptr<EtatCellule> cloner() const = 0;

    // Un etat normal peut changer d'une generation a l'autre.
    // Les cellules obstacles (bonus) redefiniront ceci a false.
    virtual bool estModifiable() const;
};

#endif
