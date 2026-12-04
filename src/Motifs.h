#ifndef MOTIFS_H
#define MOTIFS_H

#include <utility>
#include <vector>
#include "Grille.h"

enum class TypeMotif { Planeur, Clignotant, Bloc };

// Constructions pre-programmees que l'on pose pendant la simulation (bonus).
// Classe utilitaire sans etat, d'ou des methodes statiques.
class Motifs {
public:
    static void inserer(Grille& grille, TypeMotif type, int ligne, int colonne);

private:
    static const std::vector<std::pair<int, int>>& forme(TypeMotif type);
};

#endif