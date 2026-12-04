#ifndef MOTIFS_H
#define MOTIFS_H

#include "Grille.h"

// Insere des motifs predefinis dans la grille (bonus clavier) :
// 1 = planeur, 2 = clignotant, 3 = bloc.
class Motifs {
public:
    static void inserer(Grille& grille, int type, int ligne, int colonne);
};

#endif