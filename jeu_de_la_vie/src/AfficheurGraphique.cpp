#include "AfficheurGraphique.hpp"
#include "Grille.hpp"
#include <algorithm>

// Initialise les paramètres d'affichage
AfficheurGraphique::AfficheurGraphique(int tailleCellule, int delaiMs)
    : m_tailleCellule(tailleCellule), m_delaiMs(delaiMs), m_enPause(false) {}

// Gère la fenêtre SFML, les contrôles clavier et le rendu de la grille
void AfficheurGraphique::lancer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    int largeurFenetre = grille.getColonnes() * m_tailleCellule;
    int hauteurFenetre = grille.getLignes() * m_tailleCellule;

    sf::RenderWindow window(sf::VideoMode(largeurFenetre, hauteurFenetre), "Jeu de la Vie");
    sf::Clock horloge;

    // Prépare le rectangle réutilisé pour dessiner chaque cellule vivante
    sf::RectangleShape celluleShape(sf::Vector2f(
        static_cast<float>(m_tailleCellule - 1),
        static_cast<float>(m_tailleCellule - 1)
    ));
    celluleShape.setFillColor(sf::Color::White);

    while (window.isOpen()) {
        // Gestion des événements (fermeture et clavier)
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    m_enPause = !m_enPause;
                } else if (event.key.code == sf::Keyboard::Up) {
                    m_delaiMs = std::max(20, m_delaiMs - 20);
                } else if (event.key.code == sf::Keyboard::Down) {
                    m_delaiMs = std::min(1000, m_delaiMs + 20);
                }
            }
        }

        // Avance d'une génération selon le délai configuré si la simulation n'est pas en pause
        if (!m_enPause && horloge.getElapsedTime().asMilliseconds() >= m_delaiMs) {
            if (!jeu.avancerIteration()) {
                m_enPause = true;
            }
            horloge.restart();
        }

        // Dessin de l'état courant de la grille
        window.clear(sf::Color::Black);
        const Grille& grilleCourante = jeu.getGrille();

        for (int ligne = 0; ligne < grilleCourante.getLignes(); ++ligne) {
            for (int colonne = 0; colonne < grilleCourante.getColonnes(); ++colonne) {
                if (grilleCourante.getCellule(ligne, colonne).estVivante()) {
                    celluleShape.setPosition(
                        static_cast<float>(colonne * m_tailleCellule),
                        static_cast<float>(ligne * m_tailleCellule)
                    );
                    window.draw(celluleShape);
                }
            }
        }

        window.display();
    }
}