#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include "Jeu.h"

// Point d'entree logique : lit les arguments, charge le fichier,
// cree le jeu et lance la simulation dans le mode choisi.
class Application {
public:
    Application(int argc, char** argv);
    int executer();

private:
    void analyserOptions(int argc, char** argv);
    void lireIterations(const std::string& arg);
    void executerConsole(Jeu& jeu);
    void executerGraphique(Jeu& jeu);
    void traiterMotif(Jeu& jeu, class AffichageGraphique& ecran);

    std::string cheminEntree;
    std::string mode;
    int iterationMax;
    bool torique;
    bool valide;
};

#endif