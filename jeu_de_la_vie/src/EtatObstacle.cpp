#include "EtatObstacle.hpp"

// Initialise l'état de l'obstacle
EtatObstacle::EtatObstacle(bool vivante) : m_vivante(vivante) {}

// Retourne l'état de vie fixe de l'obstacle
bool EtatObstacle::estVivante() const {
    return m_vivante;
}

// Retourne toujours vrai pour un obstacle
bool EtatObstacle::estObstacle() const {
    return true;
}

// Alloue une copie de cet état obstacle
EtatCellule* EtatObstacle::cloner() const {
    return new EtatObstacle(m_vivante);
}

// Retourne '#' si l'obstacle est vivant, 'X' s'il est mort (ou '1'/'0')
char EtatObstacle::versCaractere() const {
    return m_vivante ? '1' : '0';
}