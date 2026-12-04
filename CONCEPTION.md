# Conception : Jeu de la vie
 
Diagrammes UML du programme, tenus à jour avec le code du dépôt.
Le détail des choix est expliqué dans les livrables 1 (conception) et 2 (application finale).
 
## Diagramme de classes
 
```mermaid
classDiagram
    direction LR
 
    %% ===== Présentation =====
    class Application {
        -string cheminEntree
        -string mode
        -int iterationMax
        -bool torique
        -bool valide
        +Application(argc: int, argv: char**)
        +executer() int
        -analyserOptions(argc: int, argv: char**) bool
        -lireIterations(arg: const string&) bool
        -lancer() int
        -creerAffichage(jeu: const Jeu&) unique_ptr~Affichage~
        -simuler(jeu: Jeu&, affichage: Affichage&) void
        -avancer(jeu: Jeu&, affichage: Affichage&, finSignalee: bool&) void
        -afficherUsage() void
    }
    class Affichage {
        <<abstract>>
        +afficher(grille: const Grille&, iteration: int)* void
        +estActif() bool
        +gererEvenements(jeu: Jeu&) void
        +attendre() void
        +signalerFin(iteration: int) void
    }
    class AffichageConsole {
        -string dossier
        -bool actif
        +AffichageConsole(dossier: const string&)
        +afficher(grille: const Grille&, iteration: int) void
        +estActif() bool
        +signalerFin(iteration: int) void
    }
    class AffichageGraphique {
        -sf::RenderWindow fenetre
        -int tailleCellule
        -int delaiMs
        +AffichageGraphique(lignes: int, colonnes: int, tailleCellule: int)
        +afficher(grille: const Grille&, iteration: int) void
        +estActif() bool
        +gererEvenements(jeu: Jeu&) void
        +attendre() void
        +signalerFin(iteration: int) void
        -dessinerCellule(ligne: int, colonne: int, couleur: sf::Color) void
        -couleurCellule(cellule: const Cellule&) sf::Color
        -gererTouche(touche: sf::Keyboard::Key, jeu: Jeu&) void
        -poserMotif(jeu: Jeu&, type: TypeMotif) void
    }
 
    %% ===== Métier =====
    class Jeu {
        -Grille grille
        -unique_ptr~Regle~ regle
        -int iteration
        -int iterationMax
        -bool stable
        +Jeu(grille: Grille, regle: unique_ptr~Regle~, iterationMax: int)
        +iterer() void
        +estTermine() bool
        +getGrille() const Grille&
        +getIteration() int
        +insererMotif(type: TypeMotif, ligne: int, colonne: int) void
    }
    class Grille {
        -int lignes
        -int colonnes
        -bool torique
        -vector~vector~Cellule~~ cellules
        +Grille(lignes: int, colonnes: int, torique: bool)
        +getLignes() int
        +getColonnes() int
        +getCellule(ligne: int, colonne: int) const Cellule&
        +setCellule(ligne: int, colonne: int, etat: unique_ptr~EtatCellule~) void
        +calculerGenerationSuivante(regle: const Regle&) bool
        +estIdentique(autre: const Grille&) bool
        -compterVoisinesVivantes(ligne: int, colonne: int) int
        -estVivanteA(ligne: int, colonne: int) bool
        -preparerPlage(regle: const Regle&, debut: int, fin: int) void
        -preparerToutes(regle: const Regle&) void
        -appliquerToutes() bool
    }
    class Cellule {
        -unique_ptr~EtatCellule~ etat
        -unique_ptr~EtatCellule~ prochainEtat
        +Cellule(etat: unique_ptr~EtatCellule~)
        +estVivante() bool
        +estObstacle() bool
        +preparerEtat(regle: const Regle&, nbVoisinesVivantes: int) void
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
        -bool vivant
        +EtatObstacle(vivant: bool)
        +estVivante() bool
        +estModifiable() bool
        +cloner() unique_ptr~EtatCellule~
    }
    class Regle {
        <<abstract>>
        +calculerEtat(etat: const EtatCellule&, nbVoisinesVivantes: int)* unique_ptr~EtatCellule~
    }
    class RegleConway {
        +calculerEtat(etat: const EtatCellule&, nbVoisinesVivantes: int) unique_ptr~EtatCellule~
    }
    class Motifs {
        +inserer(grille: Grille&, type: TypeMotif, ligne: int, colonne: int)$ void
        -forme(type: TypeMotif)$ const vector~pair~int, int~~&
    }
    class TypeMotif {
        <<enumeration>>
        Planeur
        Clignotant
        Bloc
    }
 
    %% ===== Données =====
    class GestionFichier {
        -int TAILLE_MAX$ = 2000
        +charger(chemin: const string&, torique: bool)$ Grille
        +sauvegarder(grille: const Grille&, chemin: const string&)$ void
        +creerDossierSortie(cheminEntree: const string&)$ string
        -lireDimensions(flux: ifstream&)$ pair~int, int~
        -lireLigne(flux: ifstream&, grille: Grille&, ligne: int)$ void
        -lireValeur(valeurs: istringstream&, ligne: int)$ int
        -placerCellule(grille: Grille&, ligne: int, colonne: int, valeur: int)$ void
        -verifierRienApres(flux: istream&, message: const string&)$ void
        -codeCellule(cellule: const Cellule&)$ int
        -effacerAnciensResultats(dossier: const string&)$ void
    }
 
    %% ===== Tests =====
    class TestsUnitaires {
        -int reussis
        -int total
        +TestsUnitaires()
        +executerTous() bool
        -verifier(nom: const string&, initiale: Grille, attendue: const Grille&, nbIterations: int) void
        -enregistrer(nom: const string&, reussi: bool) void
        -construire(lignes: int, colonnes: int, vivantes, torique: bool, obstacles)$ Grille
    }
 
    %% ===== Relations =====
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
 
    Application ..> Affichage : utilise
    Application ..> AffichageConsole : crée
    Application ..> AffichageGraphique : crée
    Application ..> Jeu : crée et pilote
    Application ..> GestionFichier : charge
    Application ..> TestsUnitaires : lance
    AffichageConsole ..> GestionFichier : sauvegarde
    AffichageGraphique ..> Jeu : insererMotif
    Affichage ..> Grille : lit
    Jeu ..> Motifs : utilise
    Motifs ..> TypeMotif
    Regle ..> EtatCellule : crée
    TestsUnitaires ..> Jeu : teste
```
 
Les membres suivis de `$` sont statiques (soulignés en UML), ceux suivis de `*` sont abstraits.
 
## Diagramme de séquence : une itération en mode graphique
 
```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant A as :Application
    participant J as :Jeu
    participant G as :Grille
    participant C as c:Cellule
    participant R as :RegleConway
    participant E as etat:EtatCellule
    participant F as :AffichageGraphique
 
    U->>A: ./main glider.txt graphique
    loop tant que affichage.estActif()
        A->>F: gererEvenements(jeu)
        A->>J: estTermine()
        J-->>A: false
        alt non terminé
            A->>J: iterer()
            J->>G: calculerGenerationSuivante(regle)
            Note over G,E: Phase 1 : préparer (on lit l'ancienne grille, on ne modifie rien)
            loop pour chaque cellule c
                G->>G: compterVoisinesVivantes(l, c)
                G->>C: preparerEtat(regle, nbVoisines)
                C->>R: calculerEtat(*etat, nbVoisines)
                R->>E: estVivante()
                E-->>R: true / false
                R-->>C: nouvel état (EtatVivant ou EtatMort)
                C->>C: prochainEtat = nouvel état
            end
            Note over G,C: Phase 2 : appliquer (toutes les cellules changent en même temps)
            loop pour chaque cellule c
                G->>C: appliquerEtat()
                C-->>G: a changé ? (bool)
            end
            G-->>J: la grille a changé ? (bool)
            J->>J: iteration++, stable = !changé
            J-->>A: fin de iterer()
            A->>J: getGrille()
            J-->>A: grille
            A->>F: afficher(grille, iteration)
        else terminé
            A->>F: signalerFin(iteration)
        end
        A->>F: attendre()
    end
```
 
## Diagramme d'activité : une exécution
 
```mermaid
flowchart TD
    D((Début)) --> L["Lancer le programme<br/>./main fichier [console|graphique] [itérations max] [torique]"]
    L --> QA{Arguments valides ?}
    QA -- non --> U["Afficher l'usage du programme<br/>(argument inconnu, nombre ≤ 0)"] --> F1((Fin))
    QA -- oui --> LF[Ouvrir et lire le fichier d'entrée]
    LF --> QF{Fichier lisible et au bon format ?}
    QF -- non --> ER["Afficher un message d'erreur clair<br/>(fichier absent, ligne manquante, valeur hors 0 à 3)"] --> F2((Fin))
    QF -- oui --> CG[Créer la grille et les cellules] --> CJ["Créer le jeu (grille + règle de Conway)"]
    CJ --> M{Mode ?}
 
    M -- console --> DO["Créer le dossier nom_fichier_out<br/>(et effacer les anciens résultats)"]
    DO --> I0["Écrire la grille initiale dans<br/>nom_fichier_out/iteration_0.txt"]
    I0 --> CI[Calculer l'itération suivante]
    CI --> EC["Écrire la grille dans<br/>nom_fichier_out/iteration_n.txt"]
    EC --> QC{"Grille encore en évolution<br/>et n < itérations max ?"}
    QC -- oui --> CI
    QC -- non --> RS["Afficher « Termine en N iterations »"] --> FIN((Fin))
 
    M -- graphique --> OF[Ouvrir la fenêtre SFML] --> AI[Afficher la grille initiale]
    AI --> QO{Fenêtre ouverte ?}
    QO -- non --> FIN
    QO -- oui --> EV["Gérer les événements<br/>(fermeture, + / - pour la vitesse, 1 2 3 pour poser un motif)"]
    EV --> QT{Jeu terminé ?}
    QT -- non --> GI[Calculer l'itération suivante] --> GA[Afficher la nouvelle grille] --> AT[Attendre le délai entre deux itérations]
    QT -- oui --> TI["Afficher « terminé » dans le titre<br/>(une seule fois)"] --> AT
    AT --> QO
```
 