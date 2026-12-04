#include "TestsUnitaires.h"
#include "EtatObstacle.h"
#include "EtatVivant.h"
#include "GestionFichier.h"
#include "Jeu.h"
#include "RegleConway.h"
#include <iostream>
#include <memory>
#include <stdexcept>

TestsUnitaires::TestsUnitaires() : reussis(0), total(0) {}

bool TestsUnitaires::executerTous() {
    reussis = 0;
    total = 0;
    testClignotant();     testClignotantPeriode();
    testBloc();           testPlaneur();
    testCelluleIsolee();  testGrilleVide();
    testPlaneurTorique(); testObstacle();
    testFichierAbsent();
    std::cout << "Resultat : " << reussis << "/" << total << " tests reussis\n";
    return reussis == total;
}

Grille TestsUnitaires::construire(int lignes, int colonnes, const Positions& vivantes,
                                  bool torique, const Positions& obstacles) {
    Grille grille(lignes, colonnes, torique);
    for (const auto& p : vivantes) { grille.setCellule(p.first, p.second, std::make_unique<EtatVivant>()); }
    for (const auto& p : obstacles) { grille.setCellule(p.first, p.second, std::make_unique<EtatObstacle>(true)); }
    return grille;
}

// Le test fait tourner un vrai Jeu pendant nbIterations, puis compare les grilles.
void TestsUnitaires::verifier(const std::string& nom, Grille initiale,
                              const Grille& attendue, int nbIterations) {
    Jeu jeu(std::move(initiale), std::make_unique<RegleConway>(), nbIterations);
    for (int i = 0; i < nbIterations; ++i) { jeu.iterer(); }
    enregistrer(nom + " (" + std::to_string(nbIterations) + " it.)",
                jeu.getGrille().estIdentique(attendue));
}

void TestsUnitaires::enregistrer(const std::string& nom, bool reussi) {
    total++;
    if (reussi) { reussis++; }
    std::cout << (reussi ? "[OK]    " : "[ECHEC] ") << nom << "\n";
}

void TestsUnitaires::testClignotant() {
    verifier("Clignotant : horizontal devient vertical",
             construire(5, 5, {{2, 1}, {2, 2}, {2, 3}}),
             construire(5, 5, {{1, 2}, {2, 2}, {3, 2}}), 1);
}

void TestsUnitaires::testClignotantPeriode() {
    Positions horizontal = {{2, 1}, {2, 2}, {2, 3}};
    verifier("Clignotant : revient a l'horizontale",
             construire(5, 5, horizontal), construire(5, 5, horizontal), 2);
}

void TestsUnitaires::testBloc() {
    Positions bloc = {{1, 1}, {1, 2}, {2, 1}, {2, 2}};
    verifier("Bloc : reste stable", construire(4, 4, bloc), construire(4, 4, bloc), 10);
}

void TestsUnitaires::testPlaneur() {
    verifier("Planeur : decale d'une case en diagonale",
             construire(10, 10, {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}),
             construire(10, 10, {{1, 2}, {2, 3}, {3, 1}, {3, 2}, {3, 3}}), 4);
}

void TestsUnitaires::testCelluleIsolee() {
    verifier("Cellule isolee : meurt", construire(3, 3, {{1, 1}}), construire(3, 3, {}), 1);
}

void TestsUnitaires::testGrilleVide() {
    verifier("Grille vide : reste vide", construire(4, 4, {}), construire(4, 4, {}), 5);
}

void TestsUnitaires::testPlaneurTorique() {
    Positions planeur = {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
    verifier("Planeur torique : revient a sa place sur une grille 6x6",
             construire(6, 6, planeur, true), construire(6, 6, planeur, true), 24);
}

void TestsUnitaires::testObstacle() {
    verifier("Obstacle vivant isole : ne meurt pas",
             construire(3, 3, {}, false, {{1, 1}}), construire(3, 3, {{1, 1}}), 3);
}

void TestsUnitaires::testFichierAbsent() {
    bool erreurDetectee = false;
    try { GestionFichier::charger("fichier_qui_n_existe_pas.txt", false); }
    catch (const std::exception&) { erreurDetectee = true; }
    enregistrer("Fichier absent : erreur detectee", erreurDetectee);
}