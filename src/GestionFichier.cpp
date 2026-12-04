#include "GestionFichier.h"
#include "EtatObstacle.h"
#include "EtatVivant.h"
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

Grille GestionFichier::charger(const std::string& chemin, bool torique) {
    std::ifstream flux(chemin);
    if (!flux) { throw std::runtime_error("Fichier introuvable : " + chemin); }
    std::pair<int, int> dimensions = lireDimensions(flux);
    Grille grille(dimensions.first, dimensions.second, torique);
    for (int l = 0; l < dimensions.first; ++l) { lireLigne(flux, grille, l); }
    verifierRienApres(flux, "Trop de lignes par rapport aux dimensions annoncees");
    return grille;
}

std::pair<int, int> GestionFichier::lireDimensions(std::ifstream& flux) {
    std::string texte;
    std::getline(flux >> std::ws, texte);
    std::istringstream valeurs(texte);
    int lignes = 0, colonnes = 0;
    bool lu = static_cast<bool>(valeurs >> lignes >> colonnes);
    if (!lu || lignes <= 0 || colonnes <= 0 || lignes > TAILLE_MAX || colonnes > TAILLE_MAX) {
        throw std::runtime_error("Dimensions invalides (premiere ligne : lignes colonnes)");
    }
    verifierRienApres(valeurs, "Dimensions invalides : la premiere ligne a trop de valeurs");
    return {lignes, colonnes};
}

void GestionFichier::lireLigne(std::ifstream& flux, Grille& grille, int ligne) {
    std::string texte;
    if (!std::getline(flux >> std::ws, texte)) {
        throw std::runtime_error("Fichier incomplet : il manque des lignes");
    }
    std::istringstream valeurs(texte);
    for (int c = 0; c < grille.getColonnes(); ++c) {
        placerCellule(grille, ligne, c, lireValeur(valeurs, ligne));
    }
    verifierRienApres(valeurs, "Ligne " + std::to_string(ligne + 2) + " : trop de valeurs");
}

int GestionFichier::lireValeur(std::istringstream& valeurs, int ligne) {
    std::string mot;
    std::string debut = "Ligne " + std::to_string(ligne + 2) + " : ";
    if (!(valeurs >> mot)) { throw std::runtime_error(debut + "il manque des valeurs"); }
    if (mot.size() != 1 || mot[0] < '0' || mot[0] > '3') {
        throw std::runtime_error(debut + "valeur invalide '" + mot + "' (attendu 0, 1, 2 ou 3)");
    }
    return mot[0] - '0';
}

void GestionFichier::placerCellule(Grille& grille, int ligne, int colonne, int valeur) {
    if (valeur == 1) { grille.setCellule(ligne, colonne, std::make_unique<EtatVivant>()); }
    else if (valeur >= 2) { grille.setCellule(ligne, colonne, std::make_unique<EtatObstacle>(valeur == 3)); }
}

void GestionFichier::verifierRienApres(std::istream& flux, const std::string& message) {
    std::string reste;
    if (flux >> reste) { throw std::runtime_error(message); }
}

// Pas d'espace en fin de ligne : meme format que le fichier d'entree.
void GestionFichier::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream flux(chemin);
    flux << grille.getLignes() << " " << grille.getColonnes() << "\n";
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            flux << (c > 0 ? " " : "") << codeCellule(grille.getCellule(l, c));
        }
        flux << "\n";
    }
    if (!flux) { throw std::runtime_error("Impossible d'ecrire le fichier " + chemin); }
}

int GestionFichier::codeCellule(const Cellule& cellule) {
    if (cellule.estObstacle()) { return cellule.estVivante() ? 3 : 2; }
    return cellule.estVivante() ? 1 : 0;
}

// Le dossier <nom>_out est cree a cote du fichier d'entree, et vide des anciens resultats.
std::string GestionFichier::creerDossierSortie(const std::string& cheminEntree) {
    fs::path entree(cheminEntree);
    fs::path dossier = entree.parent_path() / (entree.stem().string() + "_out");
    std::error_code erreur;
    fs::create_directories(dossier, erreur);
    if (erreur || !fs::is_directory(dossier)) {
        throw std::runtime_error("Impossible de creer le dossier " + dossier.string());
    }
    effacerAnciensResultats(dossier.string());
    return dossier.string();
}

void GestionFichier::effacerAnciensResultats(const std::string& dossier) {
    for (const fs::directory_entry& fichier : fs::directory_iterator(dossier)) {
        std::string nom = fichier.path().filename().string();
        if (nom.rfind("iteration_", 0) == 0) { fs::remove(fichier.path()); }
    }
}