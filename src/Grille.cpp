#include "Grille.h"
#include "EtatMort.h"

Grille::Grille(int lignes, int colonnes, bool torique)
    : lignes(lignes), colonnes(colonnes), torique(torique) {
    for (int l = 0; l < lignes; ++l) {
        std::vector<Cellule> ligne;
        for (int c = 0; c < colonnes; ++c) {
            ligne.push_back(Cellule(std::make_unique<EtatMort>()));
        }
        cellules.push_back(std::move(ligne));
    }
}

int Grille::getLignes() const { return lignes; }
int Grille::getColonnes() const { return colonnes; }

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules[ligne][colonne];
}

void Grille::setCellule(int ligne, int colonne, std::unique_ptr<EtatCellule> etat) {
    cellules[ligne][colonne] = Cellule(std::move(etat));
}

bool Grille::estVivanteA(int ligne, int colonne) const {
    if (torique) {
        ligne = (ligne + lignes) % lignes;
        colonne = (colonne + colonnes) % colonnes;
    } else if (ligne < 0 || ligne >= lignes || colonne < 0 || colonne >= colonnes) {
        return false;
    }
    return cellules[ligne][colonne].estVivante();
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) { continue; }
            if (estVivanteA(ligne + dl, colonne + dc)) { ++total; }
        }
    }
    return total;
}

void Grille::preparerToutes(const Regle& regle) {
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            cellules[l][c].preparerEtat(regle, compterVoisinesVivantes(l, c));
        }
    }
}

bool Grille::appliquerToutes() {
    bool changement = false;
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            if (cellules[l][c].appliquerEtat()) { changement = true; }
        }
    }
    return changement;
}

bool Grille::calculerGenerationSuivante(const Regle& regle) {
    preparerToutes(regle);
    return appliquerToutes();
}

bool Grille::estIdentique(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) { return false; }
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            if (cellules[l][c].estVivante() != autre.cellules[l][c].estVivante()) {
                return false;
            }
        }
    }
    return true;
}