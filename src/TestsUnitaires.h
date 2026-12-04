#ifndef TESTS_UNITAIRES_H
#define TESTS_UNITAIRES_H

#include <string>
#include <vector>
#include <utility>
#include "Grille.h"

// Verifie automatiquement que la grille evolue comme attendu
// apres une generation, sur des motifs connus du jeu de la vie.
class TestsUnitaires {
public:
    TestsUnitaires();
    bool executerTous();

private:
    using Positions = std::vector<std::pair<int, int>>;
    Grille construire(int lignes, int colonnes, const Positions& vivantes);
    void verifier(const std::string& nom, bool condition);
    void testBlinker();
    void testBloc();

    int reussis;
    int total;
};

#endif