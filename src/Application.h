#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <string>

class Jeu;
class Affichage;

// Point d'entree logique : lit les arguments, charge la grille,
// choisit l'affichage et lance la simulation.
class Application {
public:
    Application(int argc, char** argv);
    int executer();

private:
    bool analyserOptions(int argc, char** argv);
    bool lireIterations(const std::string& arg);
    int lancer();
    std::unique_ptr<Affichage> creerAffichage(const Jeu& jeu) const;
    void simuler(Jeu& jeu, Affichage& affichage);
    void avancer(Jeu& jeu, Affichage& affichage, bool& finSignalee);
    void afficherUsage() const;

    std::string cheminEntree;
    std::string mode;
    int iterationMax;
    bool torique;
    bool valide;
};

#endif