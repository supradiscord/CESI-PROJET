#include "Cellule.h"



Cellule::Cellule(std::unique_ptr<EtatCellule> etat)

    : etat(std::move(etat)) {}



bool Cellule::estVivante() const {

    return etat->estVivante();

}



void Cellule::preparerEtat(const Regle& regle, int nbVoisinesVivantes) {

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

