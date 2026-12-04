#include "Application.h"
#include "AffichageConsole.h"
#include "AffichageGraphique.h"
#include "GestionFichier.h"
#include "Jeu.h"
#include "RegleConway.h"
#include "TestsUnitaires.h"
#include <algorithm>
#include <iostream>

Application::Application(int argc, char** argv)
    : mode("console"), iterationMax(100), torique(false), valide(false) {
    if (argc < 2) { return; }
    cheminEntree = argv[1];
    valide = analyserOptions(argc, argv);
}

// Un argument inconnu rend la ligne de commande invalide (pas d'erreur silencieuse).
bool Application::analyserOptions(int argc, char** argv) {
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "console" || arg == "graphique") { mode = arg; }
        else if (arg == "torique") { torique = true; }
        else if (!lireIterations(arg)) { return false; }
    }
    return true;
}

// Accepte seulement un entier strictement positif, sans caractere en trop.
bool Application::lireIterations(const std::string& arg) {
    try {
        std::size_t lus = 0;
        int valeur = std::stoi(arg, &lus);
        if (lus != arg.size() || valeur <= 0) { return false; }
        iterationMax = valeur;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int Application::executer() {
    if (cheminEntree == "test") {
        TestsUnitaires tests;
        return tests.executerTous() ? 0 : 1;
    }
    if (!valide) { afficherUsage(); return 1; }
    return lancer();
}

int Application::lancer() {
    try {
        Jeu jeu(GestionFichier::charger(cheminEntree, torique),
                std::make_unique<RegleConway>(), iterationMax);
        std::unique_ptr<Affichage> affichage = creerAffichage(jeu);
        simuler(jeu, *affichage);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}

// Seul endroit ou Application connait les classes d'affichage concretes.
std::unique_ptr<Affichage> Application::creerAffichage(const Jeu& jeu) const {
    if (mode == "graphique") {
        int lignes = jeu.getGrille().getLignes();
        int colonnes = jeu.getGrille().getColonnes();
        int taille = std::max(4, 700 / std::max(lignes, colonnes));
        return std::make_unique<AffichageGraphique>(lignes, colonnes, taille);
    }
    return std::make_unique<AffichageConsole>(GestionFichier::creerDossierSortie(cheminEntree));
}

// Meme boucle pour les deux modes : c'est l'affichage qui decide quand elle s'arrete.
void Application::simuler(Jeu& jeu, Affichage& affichage) {
    affichage.afficher(jeu.getGrille(), jeu.getIteration());
    bool finSignalee = false;
    while (affichage.estActif()) {
        affichage.gererEvenements(jeu);
        avancer(jeu, affichage, finSignalee);
        affichage.attendre();
    }
}

void Application::avancer(Jeu& jeu, Affichage& affichage, bool& finSignalee) {
    if (!jeu.estTermine()) {
        jeu.iterer();
        affichage.afficher(jeu.getGrille(), jeu.getIteration());
        finSignalee = false;
    } else if (!finSignalee) {
        affichage.signalerFin(jeu.getIteration());
        finSignalee = true;
    }
}

void Application::afficherUsage() const {
    std::cout << "Usage : ./main <fichier> [console|graphique] [iterations] [torique]\n"
              << "        ./main test\n";
}