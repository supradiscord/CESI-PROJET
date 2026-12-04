#include "GestionFichier.h"
#include "EtatVivant.h"
#include "EtatObstacle.h"
#include <stdexcept>
#include <sys/stat.h>

std::pair<int, int> GestionFichier::lireDimensions(std::ifstream& flux) {
    int lignes = 0, colonnes = 0;
    flux >> lignes >> colonnes;
    if (!flux || lignes <= 0 || colonnes <= 0) {
        throw std::runtime_error("Dimensions invalides");
    }
    return {lignes, colonnes};
}

void GestionFichier::lireLigne(std::ifstream& flux, Grille& grille, int ligne) {
    for (int c = 0; c < grille.getColonnes(); ++c) {
        int valeur = 0;
        if (!(flux >> valeur) || valeur < 0 || valeur > 3) {
            throw std::runtime_error("Valeur invalide (attendu 0, 1, 2 ou 3)");
        }
        if (valeur == 1) { grille.setCellule(ligne, c, std::make_unique<EtatVivant>()); }
        else if (valeur == 2) { grille.setCellule(ligne, c, std::make_unique<EtatObstacle>(false)); }
        else if (valeur == 3) { grille.setCellule(ligne, c, std::make_unique<EtatObstacle>(true)); }
    }
}

Grille GestionFichier::charger(const std::string& chemin, bool torique) {
    std::ifstream flux(chemin);
    if (!flux) { throw std::runtime_error("Fichier introuvable : " + chemin); }
    auto [lignes, colonnes] = lireDimensions(flux);
    Grille grille(lignes, colonnes, torique);
    for (int l = 0; l < lignes; ++l) {
        lireLigne(flux, grille, l);
    }
    return grille;
}

void GestionFichier::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream flux(chemin);
    flux << grille.getLignes() << " " << grille.getColonnes() << "\n";
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            const Cellule& cel = grille.getCellule(l, c);
            int valeur;
            if (cel.estObstacle()) { valeur = cel.estVivante() ? 3 : 2; }
            else { valeur = cel.estVivante() ? 1 : 0; }
            flux << valeur << " ";
        }
        flux << "\n";
    }
}

std::string GestionFichier::creerDossierSortie(const std::string& cheminEntree) {
    size_t debut = cheminEntree.find_last_of("/\\");
    std::string nom = (debut == std::string::npos)
        ? cheminEntree : cheminEntree.substr(debut + 1);
    size_t point = nom.find_last_of('.');
    if (point != std::string::npos) { nom = nom.substr(0, point); }
    std::string dossier = nom + "_out";
    mkdir(dossier.c_str(), 0755);
    return dossier;
}