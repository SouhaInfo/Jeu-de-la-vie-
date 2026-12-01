#ifndef AFFICHAGE_SFML_HH
#define AFFICHAGE_SFML_HH

#include <SFML/Graphics.hpp>

class affichage_jeu_de_la_vie
{
public:
    enum class action
    {
        rien,
        inverser_cellule,
        ajouter_oscillateurligne,
        ajouter_floraison,
        ajouter_planeur,
        ajouter_oscillateurcroix,
        pause_oui_non
    };

    // zoom : 1 = cellules de 10 pixels, 2 = 20 pixels, etc.
    affichage_jeu_de_la_vie(unsigned int largeur, unsigned int hauteur, unsigned int zoom);

    bool fenetre_ouverte() const;

    // Retourne true et remplit a, x, y si l'utilisateur a fait une action, false sinon.
    bool recuperer_action_joueur(action& a, unsigned int& x, unsigned int& y);

    void affichage_commencer();
    void afficher_grille_vide();
    void afficher_cellule_vivante(unsigned int x, unsigned int y);
    void affichage_terminer();

private:
    enum class mode { inverser, ligne, floraison, planeur, croix };

    unsigned int largeur_;
    unsigned int hauteur_;
    unsigned int taille_cellule_;
    mode mode_;
    sf::RenderWindow fenetre_;
};

#endif
