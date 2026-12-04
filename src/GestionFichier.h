#ifndef GESTION_FICHIER_H
#define GESTION_FICHIER_H

#include <string>
#include <fstream>
#include <utility>
#include "Grille.h"

// Lecture / ecriture des fichiers au format impose :
// premiere ligne "lignes colonnes", puis la matrice de 0 (mort) et 1 (vivant).
class GestionFichier {
public:
    static Grille charger(const std::string& chemin, bool torique);
    static void sauvegarder(const Grille& grille, const std::string& chemin);
    static std::string creerDossierSortie(const std::string& cheminEntree);

private:
    static std::pair<int, int> lireDimensions(std::ifstream& flux);
    static void lireLigne(std::ifstream& flux, Grille& grille, int ligne);
};

#endif