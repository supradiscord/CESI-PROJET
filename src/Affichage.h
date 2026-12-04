#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "Grille.h"

class Jeu;

// Ce que doit savoir faire un affichage. Application ne manipule que cette classe.
// Les methodes non abstraites ont un comportement par defaut qui ne fait rien.
class Affichage {
public:
    virtual ~Affichage() = default;
    virtual void afficher(const Grille& grille, int iteration) = 0;
    virtual bool estActif() const;
    virtual void gererEvenements(Jeu& jeu);
    virtual void attendre();
    virtual void signalerFin(int iteration);
};

#endif