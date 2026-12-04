#pragma once
#include <string>
#include "Grille.hpp"
#include "Regle.hpp"

// Classe orchestrant la simulation du jeu de la vie (grille, regle et mode console)
class Jeu {
private:
    Grille m_grille; // grille 2D geree par le jeu (composition)
    Regle* m_regle; // pointeur vers la regle d'evolution utilisee (agregation, polymorphisme)
    int m_nbIterationsMax; // nombre maximal d'iterations a executer en mode console
    std::string m_cheminFichierEntree; // chemin du fichier contenant l'etat initial

public:
    // Constructeur : charge la grille initiale depuis cheminEntree et configure la regle et le mode torique
    Jeu(const std::string& cheminEntree, Regle* regle, int nbIterMax, bool torique = false);

    // Destructeur (ne libere pas m_regle car il s'agit d'une agregation : la regle appartient a l'appelant)
    ~Jeu();

    // Retourne une reference constante vers la grille courante (utilise par l'afficheur graphique et les tests)
    const Grille& getGrille() const;

    // Fait avancer la simulation d'une iteration (retourne vrai si au moins une cellule a evolue)
    bool avancerIteration();

    // Execute la simulation en mode console et sauvegarde chaque iteration dans <nom_fichier>_out/
    void lancerModeConsole();
};
