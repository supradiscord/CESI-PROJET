#include "GestionFichier.h"
#include "EtatVivant.h"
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
        if (!(flux >> valeur) || (valeur != 0 && valeur != 1)) {
            throw std::runtime_error("Valeur invalide (attendu 0 ou 1)");
        }
        if (valeur == 1) {
            grille.setCellule(ligne, c, std::make_unique<EtatVivant>());
        }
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
            flux << (grille.getCellule(l, c).estVivante() ? 1 : 0) << " ";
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