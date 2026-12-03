#ifndef CELLULE_H

#define CELLULE_H



#include <memory>

#include "EtatCellule.h"

#include "Regle.h"



class Cellule {

public:

    explicit Cellule(std::unique_ptr<EtatCellule> etat);



    bool estVivante() const;

    void preparerEtat(const Regle& regle, int nbVoisinesVivantes);

    bool appliquerEtat();



private:

    std::unique_ptr<EtatCellule> etat;

    std::unique_ptr<EtatCellule> prochainEtat;

};



#endif