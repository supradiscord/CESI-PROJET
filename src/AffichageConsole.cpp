#include "AffichageConsole.h"
#include "GestionFichier.h"
#include <iostream>

AffichageConsole::AffichageConsole(const std::string& dossier)
    : dossier(dossier), actif(true) {}

void AffichageConsole::afficher(const Grille& grille, int iteration) {
    std::string chemin = dossier + "/iteration_" + std::to_string(iteration) + ".txt";
    GestionFichier::sauvegarder(grille, chemin);
}

bool AffichageConsole::estActif() const { return actif; }

void AffichageConsole::signalerFin(int iteration) {
    std::cout << "Termine en " << iteration << " iterations. Resultats dans "
              << dossier << "/\n";
    actif = false;
}