#include "Application.h"
#include "GestionFichier.h"
#include "RegleConway.h"
#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "TestsUnitaires.h"
#include "Motifs.h"
#include <iostream>
#include <algorithm>
#include <SFML/System.hpp>

Application::Application(int argc, char** argv)
    : mode("console"), iterationMax(100), torique(false), valide(false) {
    if (argc < 2) { return; }
    cheminEntree = argv[1];
    analyserOptions(argc, argv);
    valide = (mode == "console" || mode == "graphique");
}

void Application::analyserOptions(int argc, char** argv) {
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "console" || arg == "graphique") { mode = arg; }
        else if (arg == "torique") { torique = true; }
        else { lireIterations(arg); }
    }
}

void Application::lireIterations(const std::string& arg) {
    try { iterationMax = std::stoi(arg); }
    catch (...) {}
}

int Application::executer() {
    if (cheminEntree == "test") {
        TestsUnitaires tests;
        return tests.executerTous() ? 0 : 1;
    }
    if (!valide) {
        std::cout << "Usage : ./main <fichier> [console|graphique] [iterations] [torique]\n";
        return 1;
    }
    try {
        Grille grille = GestionFichier::charger(cheminEntree, torique);
        Jeu jeu(std::move(grille), std::make_unique<RegleConway>(), iterationMax);
        if (mode == "graphique") { executerGraphique(jeu); }
        else { executerConsole(jeu); }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}

void Application::executerConsole(Jeu& jeu) {
    std::string dossier = GestionFichier::creerDossierSortie(cheminEntree);
    auto ecrire = [&]() {
        GestionFichier::sauvegarder(jeu.getGrille(),
            dossier + "/iteration_" + std::to_string(jeu.getIteration()) + ".txt");
    };
    ecrire();
    while (!jeu.estTermine()) {
        jeu.iterer();
        ecrire();
    }
    std::cout << "Termine en " << jeu.getIteration()
              << " iterations. Resultats dans " << dossier << "/\n";
}

void Application::executerGraphique(Jeu& jeu) {
    int lignes = jeu.getGrille().getLignes();
    int colonnes = jeu.getGrille().getColonnes();
    int taille = std::max(4, 700 / std::max(lignes, colonnes));
    AffichageGraphique ecran(lignes, colonnes, taille);
    ecran.afficher(jeu.getGrille(), jeu.getIteration());
    while (ecran.estOuverte()) {
        ecran.gererEvenements();
        traiterMotif(jeu, ecran);
        if (!jeu.estTermine()) {
            jeu.iterer();
            ecran.afficher(jeu.getGrille(), jeu.getIteration());
        }
        sf::sleep(sf::milliseconds(ecran.getDelaiMs()));
    }
}

void Application::traiterMotif(Jeu& jeu, AffichageGraphique& ecran) {
    int ligne = 0, colonne = 0;
    int motif = ecran.recupererMotif(ligne, colonne);
    if (motif == 0) { return; }
    Grille& grille = jeu.getGrilleModifiable();
    if (ligne < 0 || ligne >= grille.getLignes()) { return; }
    if (colonne < 0 || colonne >= grille.getColonnes()) { return; }
    Motifs::inserer(grille, motif, ligne, colonne);
    jeu.reactiver();
    ecran.afficher(grille, jeu.getIteration());
}