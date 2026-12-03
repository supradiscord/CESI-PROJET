#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include <memory>
#include "Cellule.h"
#include "Regle.h"

// La grille contient toutes les cellules. Elle sait compter les voisines
// vivantes et orchestrer la mise a jour synchrone en deux phases.
class Grille {
public:
    Grille(int lignes, int colonnes, bool torique);

    int getLignes() const;
    int getColonnes() const;
    const Cellule& getCellule(int ligne, int colonne) const;
    void setCellule(int ligne, int colonne, std::unique_ptr<EtatCellule> etat);

    // Calcule la generation suivante. Retourne false si rien n'a change (stable).
    bool calculerGenerationSuivante(const Regle& regle);
    bool estIdentique(const Grille& autre) const;

private:
    int compterVoisinesVivantes(int ligne, int colonne) const;
    bool estVivanteA(int ligne, int colonne) const;
    void preparerToutes(const Regle& regle);
    bool appliquerToutes();

    int lignes;
    int colonnes;
    bool torique;
    std::vector<std::vector<Cellule>> cellules;
};

#endif