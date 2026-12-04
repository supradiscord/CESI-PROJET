#include "TestsUnitaires.h"
#include "RegleConway.h"
#include "EtatVivant.h"
#include <iostream>
#include <memory>

TestsUnitaires::TestsUnitaires() : reussis(0), total(0) {}

Grille TestsUnitaires::construire(int lignes, int colonnes, const Positions& vivantes) {
    Grille grille(lignes, colonnes, false);
    for (const auto& pos : vivantes) {
        grille.setCellule(pos.first, pos.second, std::make_unique<EtatVivant>());
    }
    return grille;
}

void TestsUnitaires::verifier(const std::string& nom, bool condition) {
    total++;
    if (condition) { reussis++; std::cout << "[OK]    " << nom << "\n"; }
    else { std::cout << "[ECHEC] " << nom << "\n"; }
}

void TestsUnitaires::testBlinker() {
    RegleConway regle;
    Grille grille = construire(5, 5, {{2, 1}, {2, 2}, {2, 3}});
    grille.calculerGenerationSuivante(regle);
    Grille attendu = construire(5, 5, {{1, 2}, {2, 2}, {3, 2}});
    verifier("Blinker : horizontal devient vertical", grille.estIdentique(attendu));
}

void TestsUnitaires::testBloc() {
    RegleConway regle;
    Grille grille = construire(4, 4, {{1, 1}, {1, 2}, {2, 1}, {2, 2}});
    Grille attendu = construire(4, 4, {{1, 1}, {1, 2}, {2, 1}, {2, 2}});
    grille.calculerGenerationSuivante(regle);
    verifier("Bloc : reste stable", grille.estIdentique(attendu));
}

bool TestsUnitaires::executerTous() {
    reussis = 0;
    total = 0;
    testBlinker();
    testBloc();
    std::cout << "Resultat : " << reussis << "/" << total << " tests reussis\n";
    return reussis == total;
}