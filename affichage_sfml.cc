#include "affichage_sfml.hh"

affichage_jeu_de_la_vie::affichage_jeu_de_la_vie(unsigned int largeur, unsigned int hauteur, unsigned int zoom)
    : largeur_(largeur), hauteur_(hauteur), taille_cellule_(10 * (zoom == 0 ? 1 : zoom)), mode_(mode::inverser),
      fenetre_(sf::VideoMode(largeur * taille_cellule_, hauteur * taille_cellule_), "Jeu de la vie")
{
    fenetre_.setKeyRepeatEnabled(false);
    fenetre_.setFramerateLimit(5); // 5 tours de boucle par seconde -> 5 évolutions par seconde
}

bool affichage_jeu_de_la_vie::fenetre_ouverte() const
{
    return fenetre_.isOpen();
}

bool affichage_jeu_de_la_vie::recuperer_action_joueur(action& a, unsigned int& x, unsigned int& y)
{
    sf::Event event;
    while (fenetre_.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            fenetre_.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            switch (event.key.code)
            {
            case sf::Keyboard::Space: mode_ = mode::inverser;  break;
            case sf::Keyboard::L:     mode_ = mode::ligne;     break;
            case sf::Keyboard::F:     mode_ = mode::floraison; break;
            case sf::Keyboard::P:     mode_ = mode::planeur;   break;
            case sf::Keyboard::C:     mode_ = mode::croix;     break;
            case sf::Keyboard::Enter:
                a = action::pause_oui_non;
                x = 0; y = 0;
                return true;
            default: break;
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
        {
            if (event.mouseButton.x < 0 || event.mouseButton.y < 0) continue;
            x = static_cast<unsigned int>(event.mouseButton.x) / taille_cellule_;
            y = static_cast<unsigned int>(event.mouseButton.y) / taille_cellule_;
            if (x >= largeur_ || y >= hauteur_) continue;

            switch (mode_)
            {
            case mode::inverser:  a = action::inverser_cellule;          break;
            case mode::ligne:     a = action::ajouter_oscillateurligne;  break;
            case mode::floraison: a = action::ajouter_floraison;         break;
            case mode::planeur:   a = action::ajouter_planeur;           break;
            case mode::croix:     a = action::ajouter_oscillateurcroix;  break;
            }
            return true;
        }
    }
    return false;
}

void affichage_jeu_de_la_vie::affichage_commencer()
{
    fenetre_.clear(sf::Color::Black);
}

void affichage_jeu_de_la_vie::afficher_grille_vide()
{
    sf::RectangleShape ligne;
    ligne.setFillColor(sf::Color(40, 40, 40));

    ligne.setSize(sf::Vector2f(1.f, static_cast<float>(hauteur_ * taille_cellule_)));
    for (unsigned int i = 0; i <= largeur_; ++i)
    {
        ligne.setPosition(static_cast<float>(i * taille_cellule_), 0.f);
        fenetre_.draw(ligne);
    }

    ligne.setSize(sf::Vector2f(static_cast<float>(largeur_ * taille_cellule_), 1.f));
    for (unsigned int j = 0; j <= hauteur_; ++j)
    {
        ligne.setPosition(0.f, static_cast<float>(j * taille_cellule_));
        fenetre_.draw(ligne);
    }
}

void affichage_jeu_de_la_vie::afficher_cellule_vivante(unsigned int x, unsigned int y)
{
    sf::RectangleShape cellule(sf::Vector2f(static_cast<float>(taille_cellule_ - 1), static_cast<float>(taille_cellule_ - 1)));
    cellule.setFillColor(sf::Color::Green);
    cellule.setPosition(static_cast<float>(x * taille_cellule_ + 1), static_cast<float>(y * taille_cellule_ + 1));
    fenetre_.draw(cellule);
}

void affichage_jeu_de_la_vie::affichage_terminer()
{
    fenetre_.display();
}
