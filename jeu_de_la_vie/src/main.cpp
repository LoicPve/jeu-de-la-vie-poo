#include <iostream>
#include <string>
#include <cassert>

#include "Jeu.hpp"
#include "Grille.hpp"
#include "RegleConway.hpp"
#include "EtatVivant.hpp"
#include "EtatMort.hpp"
#include "EtatObstacle.hpp"
#include "AfficheurGraphique.hpp"

using namespace std;

// Fonction de test unitaire demandee par l'enonce :
// fait evoluer grilleInitiale sur nbIterations et verifie qu'elle est egale a grilleAttendue
bool testerGrilleApresIterations(Grille grilleInitiale, const Grille& grilleAttendue, int nbIterations, const Regle& regle) {
    for (int i = 0; i < nbIterations; i++) {
        grilleInitiale.actualiser(regle);
    }
    return grilleInitiale.estEgale(grilleAttendue);
}

// Execute la batterie de tests unitaires avec assert()
void lancerTestsUnitaires() {
    RegleConway regle;

    cout << "=== 1. TEST CLIGNOTANT (PERIODE 2) ===" << endl;
    // Grille initiale 5x5 : barre verticale au centre
    Grille clignotantVertical(5, 5);
    clignotantVertical.setEtatCellule(1, 2, new EtatVivant());
    clignotantVertical.setEtatCellule(2, 2, new EtatVivant());
    clignotantVertical.setEtatCellule(3, 2, new EtatVivant());

    // Grille attendue apres 1 iteration : barre horizontale au centre
    Grille clignotantHorizontal(5, 5);
    clignotantHorizontal.setEtatCellule(2, 1, new EtatVivant());
    clignotantHorizontal.setEtatCellule(2, 2, new EtatVivant());
    clignotantHorizontal.setEtatCellule(2, 3, new EtatVivant());

    assert(testerGrilleApresIterations(clignotantVertical, clignotantHorizontal, 1, regle));
    assert(testerGrilleApresIterations(clignotantVertical, clignotantVertical, 2, regle));
    cout << "Clignotant OK (t=1 et t=2)." << endl;

    cout << "\n=== 2. TEST BLOC STABLE ===" << endl;
    // Carre 2x2 dans une grille 4x4 : ne doit pas evoluer
    Grille bloc(4, 4);
    bloc.setEtatCellule(1, 1, new EtatVivant());
    bloc.setEtatCellule(1, 2, new EtatVivant());
    bloc.setEtatCellule(2, 1, new EtatVivant());
    bloc.setEtatCellule(2, 2, new EtatVivant());

    assert(testerGrilleApresIterations(bloc, bloc, 5, regle));
    assert(bloc.actualiser(regle) == false); // aucune cellule ne doit avoir change
    cout << "Bloc stable OK (t=5 et detection de stabilite)." << endl;

    cout << "\n=== 3. TEST CELLULE OBSTACLE (BONUS) ===" << endl;
    // Une cellule obstacle vivante isolee (0 voisin) doit rester vivante
    Grille grilleObstacle(3, 3);
    grilleObstacle.setEtatCellule(1, 1, new EtatObstacle(true));

    assert(testerGrilleApresIterations(grilleObstacle, grilleObstacle, 3, regle));
    cout << "Cellule obstacle OK (t=3)." << endl;

    cout << "\nTous les tests unitaires ont reussi !" << endl;
}

// Affiche l'aide d'utilisation du programme dans la console
void afficherAide(const string& nomProgramme) {
    cout << "Utilisation :" << endl;
    cout << "  " << nomProgramme << " --test" << endl;
    cout << "  " << nomProgramme << " <fichier_grille> gui [torique]" << endl;
    cout << "  " << nomProgramme << " <fichier_grille> console [nb_iterations] [torique]" << endl;
    cout << "Exemples :" << endl;
    cout << "  " << nomProgramme << " grilles/planeur.txt gui" << endl;
    cout << "  " << nomProgramme << " grilles/planeur.txt console 10 torique" << endl;
}

// Point d'entree du programme :
// argc = nombre total de mots saisis dans le terminal (incluant le nom de l'executable)
// argv = tableau contenant chaque mot separe par un espace (argv[0] = "./jeu_de_la_vie")
int main(int argc, char* argv[]) {
    // Si aucun argument n'est fourni apres le nom du programme, on affiche l'aide et on quitte
    if (argc < 2) {
        afficherAide(argv[0]);
        return 0;
    }

    // argv[1] correspond soit a "--test", soit au chemin du fichier grille d'entree
    string premierArg = argv[1];

    // Mode tests unitaires : execute les verifications assert() puis termine le programme
    if (premierArg == "--test") {
        lancerTestsUnitaires();
        return 0;
    }

    // Lecture des parametres principaux de simulation
    string cheminFichier = premierArg; // argv[1] : chemin du fichier contenant la grille initiale
    string mode = (argc >= 3) ? argv[2] : "gui"; // argv[2] : "gui" ou "console" ("gui" par defaut si absent)
    int nbIterationsMax = 10; // nombre d'iterations par defaut en mode console
    bool torique = false; // mode normal (bords fermes) par defaut

    // Parcours des arguments optionnels a partir de argv[3] (ex: "10" et/ou "torique")
    for (int i = 3; i < argc; i++) {
        string arg = argv[i];
        if (arg == "torique") {
            torique = true; // active le mode torique (bords opposes relies)
        } else {
            nbIterationsMax = stoi(arg); // convertit l'argument texte (ex: "10") en entier (10)
        }
    }

    // Creation de la regle de Conway via un pointeur sur la classe mere abstraite Regle (polymorphisme)
    Regle* regle = new RegleConway();
    // Initialisation du moteur de jeu avec la grille du fichier, la regle, le nb max d'iterations et le mode torique
    Jeu jeu(cheminFichier, regle, nbIterationsMax, torique);

    // Lancement du mode choisi par l'utilisateur
    if (mode == "console") {
        jeu.lancerModeConsole();
    } else if (mode == "gui") {
        // Cree l'afficheur SFML : 20 pixels par cellule, 150 ms entre deux iterations
        AfficheurGraphique afficheur(20, 150);
        afficheur.lancer(jeu);
    } else {
        cerr << "Mode inconnu : " << mode << " (attendu : console ou gui)." << endl;
        afficherAide(argv[0]);
    }

    // Liberation de la regle allouee par new (agregation : main reste proprietaire de regle)
    delete regle;
    return 0;
}
