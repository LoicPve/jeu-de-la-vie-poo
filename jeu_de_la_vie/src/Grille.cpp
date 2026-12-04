#include "Grille.hpp"
#include "EtatVivant.hpp"
#include "EtatMort.hpp"

#include <iostream>
#include <fstream>

using namespace std;

// Constructeur : initialise les dimensions, le mode torique et remplit la matrice 2D de cellules mortes par defaut
Grille::Grille(int lignes, int colonnes, bool torique)
    : m_lignes(lignes),
      m_colonnes(colonnes),
      m_torique(torique),
      m_cellules(lignes, vector<Cellule>(colonnes)) {}

// Retourne le nombre de lignes de la grille
int Grille::getLignes() const {
    return m_lignes;
}

// Retourne le nombre de colonnes de la grille
int Grille::getColonnes() const {
    return m_colonnes;
}

// Retourne vrai si les bords opposes de la grille sont relies (mode torique)
bool Grille::estTorique() const {
    return m_torique;
}

// Active ou desactive le mode torique
void Grille::setTorique(bool torique) {
    m_torique = torique;
}

// Retourne une reference constante vers la cellule situee a (ligne, colonne) sans la copier
const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return m_cellules[ligne][colonne];
}

// Remplace l'etat de la cellule situee a (ligne, colonne) par nouvelEtat
void Grille::setEtatCellule(int ligne, int colonne, EtatCellule* nouvelEtat) {
    m_cellules[ligne][colonne].setEtat(nouvelEtat);
}

// Compte le nombre de cellules vivantes parmi les 8 voisines de (ligne, colonne)
int Grille::compterVoisinsVivants(int ligne, int colonne) const {
    int voisins = 0;

    // Parcours du carre 3x3 centre sur la cellule :
    // dl = decalage en ligne (-1 : au-dessus, 0 : meme ligne, +1 : en dessous)
    // dc = decalage en colonne (-1 : a gauche, 0 : meme colonne, +1 : a droite)
    for (int dl = -1; dl <= 1; dl++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dl == 0 && dc == 0) {
                continue; // (0, 0) correspond a la cellule centrale elle-meme : on passe a la voisine suivante
            }

            // Coordonnees (l, c) de la cellule voisine testee
            int l = ligne + dl;
            int c = colonne + dc;

            if (m_torique) {
                // Mode torique : les bords opposes sont relies grace au modulo
                // L'ajout de m_lignes / m_colonnes evite un indice negatif quand l ou c vaut -1
                l = (l + m_lignes) % m_lignes;
                c = (c + m_colonnes) % m_colonnes;
            } else {
                // Mode normal : verifie si la voisine sort des 4 bords de la grille
                // (l < 0 : au-dessus du bord haut, l >= m_lignes : sous le bord bas,
                //  c < 0 : a gauche du bord gauche, c >= m_colonnes : a droite du bord droit)
                if (l < 0 || l >= m_lignes || c < 0 || c >= m_colonnes) {
                    continue; // case hors de la grille : on ne la lit pas et on passe a la voisine suivante
                }
            }

            if (m_cellules[l][c].estVivante()) {
                voisins++; // la voisine est vivante : on incremente le compteur
            }
        }
    }

    return voisins;
}

// Calcule l'etat de toute la grille a l'iteration suivante (t+1) a l'aide d'une grille tampon
bool Grille::actualiser(const Regle& regle) {
    // Grille temporaire pour ne pas modifier la grille courante pendant le calcul des voisins
    vector<vector<Cellule>> nouvellesCellules(m_lignes, vector<Cellule>(m_colonnes));
    bool aEvolue = false;

    for (int l = 0; l < m_lignes; l++) {
        for (int c = 0; c < m_colonnes; c++) {
            int nbVoisins = compterVoisinsVivants(l, c);

            // Appel polymorphique : la grille utilise la regle sans connaitre sa classe concrete
            EtatCellule* nouvelEtat = regle.calculerProchainEtat(m_cellules[l][c].getEtat(), nbVoisins);

            // Detecte si au moins une cellule change d'etat entre t et t+1
            if (nouvelEtat->estVivante() != m_cellules[l][c].estVivante()) {
                aEvolue = true;
            }

            nouvellesCellules[l][c].setEtat(nouvelEtat);
        }
    }

    // Remplace l'ancienne grille (t) par la nouvelle (t+1)
    m_cellules = nouvellesCellules;
    return aEvolue;
}

// Verifie si deux grilles ont les memes dimensions et les memes etats vivant/mort
bool Grille::estEgale(const Grille& autre) const {
    if (m_lignes != autre.m_lignes || m_colonnes != autre.m_colonnes) {
        return false;
    }

    for (int l = 0; l < m_lignes; l++) {
        for (int c = 0; c < m_colonnes; c++) {
            if (m_cellules[l][c].estVivante() != autre.m_cellules[l][c].estVivante()) {
                return false;
            }
        }
    }

    return true;
}

// Charge les dimensions et la matrice de 0/1 depuis un fichier texte
bool Grille::chargerDepuisFichier(const string& chemin) {
    ifstream fichier(chemin);
    if (!fichier.is_open()) {
        return false; // echec d'ouverture du fichier
    }

    int lignes = 0;
    int colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        return false; // format des dimensions invalide
    }

    m_lignes = lignes;
    m_colonnes = colonnes;
    m_cellules = vector<vector<Cellule>>(m_lignes, vector<Cellule>(m_colonnes));

    for (int l = 0; l < m_lignes; l++) {
        for (int c = 0; c < m_colonnes; c++) {
            int valeur = 0;
            if (!(fichier >> valeur)) {
                return false; // fichier incomplet ou invalide
            }

            if (valeur == 1) {
                m_cellules[l][c].setEtat(new EtatVivant());
            } else {
                m_cellules[l][c].setEtat(new EtatMort());
            }
        }
    }

    return true;
}

// Ecrit les dimensions et l'etat de chaque cellule dans un fichier texte au format de l'enonce
bool Grille::sauvegarderDansFichier(const string& chemin) const {
    ofstream fichier(chemin);
    if (!fichier.is_open()) {
        return false; // impossible de creer ou d'ouvrir le fichier en ecriture
    }

    fichier << m_lignes << " " << m_colonnes << "\n";

    for (int l = 0; l < m_lignes; l++) {
        for (int c = 0; c < m_colonnes; c++) {
            fichier << m_cellules[l][c].getEtat().versCaractere();
            if (c < m_colonnes - 1) {
                fichier << " ";
            }
        }
        fichier << "\n";
    }

    return true;
}

// Affiche la grille dans la console (0 pour morte, 1 pour vivante)
void Grille::afficherConsole() const {
    for (int l = 0; l < m_lignes; l++) {
        for (int c = 0; c < m_colonnes; c++) {
            cout << m_cellules[l][c].getEtat().versCaractere() << " ";
        }
        cout << endl;
    }
}