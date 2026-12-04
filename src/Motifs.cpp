#include "Motifs.h"
#include "EtatVivant.h"

const std::vector<std::pair<int, int>>& Motifs::forme(TypeMotif type) {
    static const std::vector<std::vector<std::pair<int, int>>> formes = {
        {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}},  // planeur
        {{0, 0}, {0, 1}, {0, 2}},                  // clignotant
        {{0, 0}, {0, 1}, {1, 0}, {1, 1}}};         // bloc
    return formes[static_cast<int>(type)];
}

// Les cases qui sortent de la grille sont ignorees, et un obstacle n'est jamais ecrase.
void Motifs::inserer(Grille& grille, TypeMotif type, int ligne, int colonne) {
    for (const auto& p : forme(type)) {
        int l = ligne + p.first;
        int c = colonne + p.second;
        bool dedans = l >= 0 && l < grille.getLignes() && c >= 0 && c < grille.getColonnes();
        if (dedans && !grille.getCellule(l, c).estObstacle()) {
            grille.setCellule(l, c, std::make_unique<EtatVivant>());
        }
    }
}