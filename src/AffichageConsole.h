#ifndef AFFICHAGE_CONSOLE_H
#define AFFICHAGE_CONSOLE_H

#include <string>
#include "Affichage.h"

// Mode console : chaque iteration est ecrite dans un fichier du dossier de sortie.
class AffichageConsole : public Affichage {
public:
    explicit AffichageConsole(const std::string& dossier);
    void afficher(const Grille& grille, int iteration) override;
    bool estActif() const override;
    void signalerFin(int iteration) override;

private:
    std::string dossier;
    bool actif;
};

#endif