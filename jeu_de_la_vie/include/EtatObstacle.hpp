#pragma once

#include "EtatCellule.hpp"

// Représente l'état d'une cellule obstacle (vivante ou morte, mais immuable)
class EtatObstacle : public EtatCellule {
private:
    bool m_vivante;

public:
    // Initialise l'état de l'obstacle (vivant ou mort)
    EtatObstacle(bool vivante);

    // Indique si la cellule obstacle est vivante
    bool estVivante() const override;

    // Indique que cette cellule est un obstacle
    bool estObstacle() const override;

    // Duplique l'état obstacle courant
    EtatCellule* cloner() const override;

    // Retourne le caractère représentant l'obstacle pour l'affichage console
    char versCaractere() const override;
};