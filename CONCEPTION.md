# Conception — Jeu de la vie

## Diagramme de classes

```mermaid
classDiagram
    direction TB

    namespace Presentation {
        class Application {
            -string cheminEntree
            -string mode
            -int iterationMax
            +Application(int argc, char** argv)
            +executer() int
            -executerConsole(Jeu& jeu) void
            -executerGraphique(Jeu& jeu) void
        }
        class Affichage {
            <<abstract>>
            +afficher(const Grille& grille, int iteration)* void
        }
        class AffichageConsole {
            +afficher(const Grille& grille, int iteration) void
        }
        class AffichageGraphique {
            -sf::RenderWindow fenetre
            -int tailleCellule
            -int delaiMs
            +AffichageGraphique(int lignes, int colonnes, int tailleCellule)
            +afficher(const Grille& grille, int iteration) void
            +estOuverte() bool
            +gererEvenements() void
            +getDelaiMs() int
            -dessinerCellule(int ligne, int colonne) void
        }
    }

    namespace Metier {
        class Jeu {
            -Grille grille
            -unique_ptr~Regle~ regle
            -int iteration
            -int iterationMax
            -bool stable
            +Jeu(Grille grille, unique_ptr~Regle~ regle, int iterationMax)
            +iterer() void
            +estTermine() bool
            +getGrille() const Grille&
            +getIteration() int
        }
        class Grille {
            -int lignes
            -int colonnes
            -bool torique
            -vector~vector~Cellule~~ cellules
            +Grille(int lignes, int colonnes, bool torique)
            +getLignes() int
            +getColonnes() int
            +getCellule(int ligne, int colonne) const Cellule&
            +setCellule(int ligne, int colonne, unique_ptr~EtatCellule~ etat) void
            +calculerGenerationSuivante(const Regle& regle) bool
            +estIdentique(const Grille& autre) bool
            -compterVoisinesVivantes(int ligne, int colonne) int
            -estVivanteA(int ligne, int colonne) bool
            -preparerToutes(const Regle& regle) void
            -appliquerToutes() bool
        }
        class Cellule {
            -unique_ptr~EtatCellule~ etat
            -unique_ptr~EtatCellule~ prochainEtat
            +Cellule(unique_ptr~EtatCellule~ etat)
            +estVivante() bool
            +preparerEtat(const Regle& regle, int nbVoisinesVivantes) void
            +appliquerEtat() bool
        }
        class EtatCellule {
            <<abstract>>
            +estVivante()* bool
            +cloner()* unique_ptr~EtatCellule~
            +estModifiable() bool
        }
        class EtatVivant {
            +estVivante() bool
            +cloner() unique_ptr~EtatCellule~
        }
        class EtatMort {
            +estVivante() bool
            +cloner() unique_ptr~EtatCellule~
        }
        class EtatObstacle {
            <<bonus>>
            -bool vivant
            +EtatObstacle(bool vivant)
            +estVivante() bool
            +estModifiable() bool
            +cloner() unique_ptr~EtatCellule~
        }
        class Regle {
            <<abstract>>
            +calculerEtat(const EtatCellule& etat, int nbVoisinesVivantes)* unique_ptr~EtatCellule~
        }
        class RegleConway {
            +calculerEtat(const EtatCellule& etat, int nbVoisinesVivantes) unique_ptr~EtatCellule~
        }
    }

    namespace Donnees {
        class GestionFichier {
            +charger(const string& chemin)$ Grille
            +sauvegarder(const Grille& grille, const string& chemin)$ void
            +creerDossierSortie(const string& cheminEntree)$ string
            -lireDimensions(ifstream& flux)$ pair~int,int~
            -lireLigne(ifstream& flux, Grille& grille, int ligne)$ void
        }
    }

    namespace Tests {
        class TestsUnitaires {
            +verifierGrille(const string& initiale, int nbIterations, const string& attendue)$ bool
            +lancerTous()$ int
        }
    }

    Affichage <|-- AffichageConsole
    Affichage <|-- AffichageGraphique
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    EtatCellule <|-- EtatObstacle
    Regle <|-- RegleConway

    Jeu *-- "1" Grille
    Jeu *-- "1" Regle
    Grille *-- "1..*" Cellule
    Cellule *-- "1..2" EtatCellule

    Application ..> GestionFichier : charge / sauvegarde
    Application ..> Jeu : crée et pilote
    Application ..> Affichage : utilise
    Affichage ..> Grille : lit
    Regle ..> EtatCellule : crée
    GestionFichier ..> Grille : crée
    TestsUnitaires ..> Jeu
    TestsUnitaires ..> GestionFichier
```

## Diagramme de séquence — calcul d'une itération (mode graphique)

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant App as :Application
    participant Jeu as :Jeu
    participant G as :Grille
    participant C as c:Cellule
    participant R as :RegleConway
    participant E as etat:EtatCellule
    participant Aff as :AffichageGraphique

    U->>App: ./main glider.txt graphique
    activate App
    loop tant que la fenêtre est ouverte
        App->>Aff: gererEvenements()
        App->>Jeu: estTermine()
        Jeu-->>App: false
        App->>+Jeu: iterer()
        Jeu->>+G: calculerGenerationSuivante(regle)

        rect rgb(230, 240, 255)
            Note over G,E: Phase 1 : préparer (on lit l'ancienne grille, on ne modifie rien)
            loop pour chaque cellule c
                G->>G: compterVoisinesVivantes(l, c)
                G->>+C: preparerEtat(regle, nbVoisines)
                C->>+R: calculerEtat(*etat, nbVoisines)
                R->>E: estVivante()
                E-->>R: true / false
                R-->>-C: nouvel état (EtatVivant ou EtatMort)
                C->>C: prochainEtat = nouvel état
                deactivate C
            end
        end

        rect rgb(230, 255, 230)
            Note over G,C: Phase 2 : appliquer (toutes les cellules changent en même temps)
            loop pour chaque cellule c
                G->>C: appliquerEtat()
                C-->>G: a changé ? (bool)
            end
        end

        G-->>-Jeu: la grille a changé ? (bool)
        Jeu->>Jeu: iteration++, stable = !changé
        Jeu-->>-App: fin de iterer()
        App->>Jeu: getGrille()
        Jeu-->>App: grille
        App->>Aff: afficher(grille, iteration)
        App->>App: attendre(delaiMs)
    end
    deactivate App
```

## Diagramme d'activité — une exécution

```mermaid
flowchart TD
    start(( )) --> lancer("Lancer le programme<br/>./main &lt;fichier&gt; [console|graphique] [itérations max]")
    lancer --> dArgs{"Arguments valides ?"}
    dArgs -- non --> usage("Afficher l'usage du programme") --> fin1((( )))
    dArgs -- oui --> lire("Ouvrir et lire le fichier d'entrée")
    lire --> dFich{"Fichier lisible et<br/>au bon format ?"}
    dFich -- non --> err("Afficher un message d'erreur clair<br/>(fichier absent, dimensions, valeur ≠ 0/1)") --> fin2((( )))
    dFich -- oui --> grille("Créer la grille et les cellules")
    grille --> jeu("Créer le jeu (grille + règle de Conway)")
    jeu --> dMode{"Mode ?"}

    dMode -- console --> dossier("Créer le dossier &lt;nom_fichier&gt;_out")
    dossier --> cIter("Calculer l'itération suivante")
    cIter --> cEcrire("Écrire la grille dans<br/>&lt;nom_fichier&gt;_out/iteration_&lt;n&gt;.txt")
    cEcrire --> dCont{"Grille encore en évolution<br/>et n &lt; itérations max ?"}
    dCont -- oui --> cIter
    dCont -- non --> resume("Afficher un résumé dans la console")
    resume --> fusion{ }

    dMode -- graphique --> fenetre("Ouvrir la fenêtre SFML")
    fenetre --> init("Afficher la grille initiale")
    init --> dOuv{"Fenêtre ouverte ?"}
    dOuv -- oui --> evts("Gérer les événements<br/>(fermeture, touches + / - pour la vitesse)")
    evts --> dFini{"Jeu terminé ?"}
    dFini -- non --> gIter("Calculer l'itération suivante")
    gIter --> gAff("Afficher la nouvelle grille")
    gAff --> attendre("Attendre le délai entre deux itérations")
    dFini -- oui --> attendre
    attendre --> dOuv
    dOuv -- non --> fusion
    fusion --> fin((( )))

    style start fill:#000,stroke:#000
    style fin fill:#000,stroke:#000
    style fin1 fill:#000,stroke:#000
    style fin2 fill:#000,stroke:#000
```
