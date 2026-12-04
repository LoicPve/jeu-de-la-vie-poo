#pragma once
#include <vector>
#include <string>
#include "Cellule.hpp"
#include "Regle.hpp"

// Classe representant la grille 2D composee de cellules
class Grille {
private:
    int m_lignes; // nombre de lignes de la grille
    int m_colonnes; // nombre de colonnes de la grille
    bool m_torique; // vrai si les bords opposes sont relies (grille torique)
    std::vector<std::vector<Cellule>> m_cellules; // matrice 2D contenant toutes les cellules

public:
    // Constructeur : initialise une grille de dimensions donnees remplie de cellules mortes
    Grille(int lignes = 0, int colonnes = 0, bool torique = false);

    int getLignes() const; // retourne le nombre de lignes
    int getColonnes() const; // retourne le nombre de colonnes
    bool estTorique() const; // retourne vrai si la grille est en mode torique
    void setTorique(bool torique); // active ou desactive le mode torique

    // Retourne une reference constante vers la cellule situee aux coordonnees (ligne, colonne)
    const Cellule& getCellule(int ligne, int colonne) const;

    // Remplace l'etat de la cellule aux coordonnees (ligne, colonne) par un nouvel etat alloue
    void setEtatCellule(int ligne, int colonne, EtatCellule* nouvelEtat);

    // Compte le nombre de cellules voisines vivantes autour de la case (ligne, colonne)
    int compterVoisinsVivants(int ligne, int colonne) const;

    // Calcule l'iteration suivante (t+1) en appliquant la regle donnee (retourne vrai si au moins une cellule a change)
    bool actualiser(const Regle& regle);

    // Compare deux grilles cellule par cellule (utilisee notamment pour les tests unitaires)
    bool estEgale(const Grille& autre) const;

    // Charge les dimensions et l'etat initial de la grille depuis un fichier texte
    bool chargerDepuisFichier(const std::string& chemin);

    // Sauvegarde les dimensions et l'etat actuel de la grille dans un fichier texte
    bool sauvegarderDansFichier(const std::string& chemin) const;

    // Affiche l'etat courant de la grille dans la console
    void afficherConsole() const;
};
