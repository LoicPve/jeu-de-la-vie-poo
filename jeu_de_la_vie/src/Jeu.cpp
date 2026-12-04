#include "Jeu.hpp"
#include <iostream>
#include <filesystem>

using namespace std;

// Constructeur : initialise les attributs puis charge la grille initiale depuis le fichier d'entree
Jeu::Jeu(const string& cheminEntree, Regle* regle, int nbIterMax, bool torique)
    : m_grille(0, 0, torique),
      m_regle(regle),
      m_nbIterationsMax(nbIterMax),
      m_cheminFichierEntree(cheminEntree) {
    if (!m_grille.chargerDepuisFichier(m_cheminFichierEntree)) {
        cerr << "Erreur : impossible de charger la grille depuis " << m_cheminFichierEntree << endl;
    }
    m_grille.setTorique(torique);
}

// Destructeur : m_grille est detruit automatiquement (composition), m_regle reste gere par l'appelant (agregation)
Jeu::~Jeu() {}

// Retourne la grille courante en lecture seule (sans copie)
const Grille& Jeu::getGrille() const {
    return m_grille;
}

// Calcule la generation suivante en appliquant la regle courante a la grille
bool Jeu::avancerIteration() {
    if (m_regle == nullptr) {
        return false;
    }
    return m_grille.actualiser(*m_regle);
}

// Lance la simulation en mode console et ecrit chaque generation dans <nom_fichier>_out/
void Jeu::lancerModeConsole() {
    if (m_grille.getLignes() == 0 || m_grille.getColonnes() == 0) {
        cerr << "Erreur : la grille est vide, arret du mode console." << endl;
        return;
    }

    // Construit le nom du dossier de sortie a partir du nom du fichier d'entree (sans extension)
    filesystem::path chemin(m_cheminFichierEntree);
    string dossierSortie = chemin.stem().string() + "_out";
    filesystem::create_directories(dossierSortie); // cree le dossier s'il n'existe pas encore

    // Sauvegarde de l'etat initial (iteration 0)
    m_grille.sauvegarderDansFichier(dossierSortie + "/iteration_0.txt");
    cout << "Iteration 0 :" << endl;
    m_grille.afficherConsole();

    // Boucle principale : s'arrete apres m_nbIterationsMax ou des que l'automate n'evolue plus
    for (int i = 1; i <= m_nbIterationsMax; i++) {
        bool aEvolue = avancerIteration();

        if (!aEvolue) {
            cout << "Automate stabilise a l'iteration " << i << " (plus aucune evolution)." << endl;
            break;
        }

        m_grille.sauvegarderDansFichier(dossierSortie + "/iteration_" + to_string(i) + ".txt");
        cout << "Iteration " << i << " :" << endl;
        m_grille.afficherConsole();
    }

    cout << "Resultats enregistres dans le dossier : " << dossierSortie << "/" << endl;
}
