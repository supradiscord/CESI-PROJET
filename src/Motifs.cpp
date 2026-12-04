#include "Motifs.h"
#include "EtatVivant.h"
#include <vector>
#include <utility>

void Motifs::inserer(Grille& grille, int type, int ligne, int colonne) {
    static const std::vector<std::vector<std::pair<int, int>>> formes = {
        {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}, // 1 : planeur
        {{0, 0}, {0, 1}, {0, 2}},                 // 2 : clignotant
        {{0, 0}, {0, 1}, {1, 0}, {1, 1}}          // 3 : bloc
    };
    if (type < 1 || type > 3) { return; }
    for (const auto& p : formes[type - 1]) {
        int l = (ligne + p.first) % grille.getLignes();
        int c = (colonne + p.second) % grille.getColonnes();
        grille.setCellule(l, c, std::make_unique<EtatVivant>());
    }
}