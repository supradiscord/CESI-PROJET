#include "RegleConway.h"
#include "EtatVivant.h"
#include "EtatMort.h"

std::unique_ptr<EtatCellule> RegleConway::calculerEtat(
    const EtatCellule& etat, int nbVoisinesVivantes) const {
    // Vivante a la generation suivante si : exactement 3 voisines,
    // ou deja vivante avec 2 voisines. Sinon : morte.
    bool devientVivante = (nbVoisinesVivantes == 3)
        || (etat.estVivante() && nbVoisinesVivantes == 2);

    if (devientVivante) {
        return std::make_unique<EtatVivant>();
    }
    return std::make_unique<EtatMort>();
}
