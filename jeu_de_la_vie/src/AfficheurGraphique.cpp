#include "AfficheurGraphique.hpp"
#include "Grille.hpp"
#include <algorithm>

// Initialise les paramètres d'affichage
AfficheurGraphique::AfficheurGraphique(int tailleCellule, int delaiMs)
    : m_tailleCellule(tailleCellule), m_delaiMs(delaiMs), m_enPause(false) {}

// Gère la fenêtre SFML, les contrôles clavier et le rendu de la grille
void AfficheurGraphique::lancer(Jeu& jeu) {
    const Grille& grille = jeu.getGrille();
    unsigned int largeurFenetre = static_cast<unsigned int>(grille.getColonnes() * m_tailleCellule);
    unsigned int hauteurFenetre = static_cast<unsigned int>(grille.getLignes() * m_tailleCellule);

    // Compilation conditionnelle selon la version de SFML installee sur la machine :
    // le preprocesseur ne garde qu'une seule des deux lignes avant la compilation
#if SFML_VERSION_MAJOR >= 3
    // SFML 3 : sf::VideoMode attend un vecteur {largeur, hauteur}
    sf::RenderWindow window(sf::VideoMode({largeurFenetre, hauteurFenetre}), "Jeu de la Vie");
#else
    // SFML 2 : sf::VideoMode attend directement deux entiers (largeur, hauteur)
    sf::RenderWindow window(sf::VideoMode(largeurFenetre, hauteurFenetre), "Jeu de la Vie");
#endif
    sf::Clock horloge; // chronometre permettant de mesurer le temps ecoule entre deux generations (m_delaiMs)

    // Prépare le rectangle réutilisé pour dessiner chaque cellule vivante
    sf::RectangleShape celluleShape(sf::Vector2f(
        static_cast<float>(m_tailleCellule - 1),
        static_cast<float>(m_tailleCellule - 1)
    ));
    celluleShape.setFillColor(sf::Color::White);

    while (window.isOpen()) {
        // Gestion des evenements (fermeture et clavier) adaptee a la version de SFML (3 ou 2)
#if SFML_VERSION_MAJOR >= 3
        // SFML 3 : pollEvent() retourne un evenement optionnel teste avec is<> et getIf<>
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* touche = event->getIf<sf::Event::KeyPressed>()) {
                if (touche->code == sf::Keyboard::Key::Space) {
                    m_enPause = !m_enPause; // Espace : met en pause ou reprend la simulation
                } else if (touche->code == sf::Keyboard::Key::Up) {
                    m_delaiMs = std::max(20, m_delaiMs - 20); // Fleche Haut : reduit le delai (accelere)
                } else if (touche->code == sf::Keyboard::Key::Down) {
                    m_delaiMs = std::min(1000, m_delaiMs + 20); // Fleche Bas : augmente le delai (ralentit)
                }
            }
        }
#else
        // SFML 2 : pollEvent(event) remplit une variable sf::Event testee avec event.type
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    m_enPause = !m_enPause; // Espace : met en pause ou reprend la simulation
                } else if (event.key.code == sf::Keyboard::Up) {
                    m_delaiMs = std::max(20, m_delaiMs - 20); // Fleche Haut : reduit le delai (accelere)
                } else if (event.key.code == sf::Keyboard::Down) {
                    m_delaiMs = std::min(1000, m_delaiMs + 20); // Fleche Bas : augmente le delai (ralentit)
                }
            }
        }
#endif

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
                    celluleShape.setPosition(sf::Vector2f(
                        static_cast<float>(colonne * m_tailleCellule),
                        static_cast<float>(ligne * m_tailleCellule)
                    ));
                    window.draw(celluleShape);
                }
            }
        }

        window.display();
    }
}