#ifndef TESTS_UNITAIRES_H
#define TESTS_UNITAIRES_H

#include <string>
#include <utility>
#include <vector>
#include "Grille.h"

// Tests du moteur : on part d'une grille, on fait N iterations,
// et on compare le resultat a la grille attendue.
class TestsUnitaires {
public:
    TestsUnitaires();
    bool executerTous();

private:
    using Positions = std::vector<std::pair<int, int>>;

    static Grille construire(int lignes, int colonnes, const Positions& vivantes,
                             bool torique = false, const Positions& obstacles = {});
    void verifier(const std::string& nom, Grille initiale, const Grille& attendue, int nbIterations);
    void enregistrer(const std::string& nom, bool reussi);

    void testClignotant();
    void testClignotantPeriode();
    void testBloc();
    void testPlaneur();
    void testCelluleIsolee();
    void testGrilleVide();
    void testPlaneurTorique();
    void testObstacle();
    void testFichierAbsent();

    int reussis;
    int total;
};

#endif