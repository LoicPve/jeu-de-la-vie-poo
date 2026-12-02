#pragma once

#include <SFML/Graphics.hpp>
#include "Jeu.hpp"

// Gère l'affichage graphique de la simulation avec SFML
class AfficheurGraphique {
private:
    int m_tailleCellule;
    int m_delaiMs;
    bool m_enPause;

public:
    // Initialise la taille d'une cellule (en pixels), le délai entre générations et l'état de pause
    AfficheurGraphique(int tailleCellule = 15, int delaiMs = 100);

    // Ouvre la fenêtre graphique et lance la boucle principale d'affichage
    void lancer(Jeu& jeu);
};