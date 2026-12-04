#ifndef GESTION_FICHIER_H
#define GESTION_FICHIER_H

#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include "Grille.h"

// Lecture et ecriture des fichiers de grille.
// Format : "lignes colonnes" sur la premiere ligne, puis la matrice
// (0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant).
// Classe utilitaire sans etat, d'ou des methodes statiques.
class GestionFichier {
public:
    static Grille charger(const std::string& chemin, bool torique);
    static void sauvegarder(const Grille& grille, const std::string& chemin);
    static std::string creerDossierSortie(const std::string& cheminEntree);

private:
    static constexpr int TAILLE_MAX = 2000;

    static std::pair<int, int> lireDimensions(std::ifstream& flux);
    static void lireLigne(std::ifstream& flux, Grille& grille, int ligne);
    static int lireValeur(std::istringstream& valeurs, int ligne);
    static void placerCellule(Grille& grille, int ligne, int colonne, int valeur);
    static void verifierRienApres(std::istream& flux, const std::string& message);
    static int codeCellule(const Cellule& cellule);
    static void effacerAnciensResultats(const std::string& dossier);
};

#endif