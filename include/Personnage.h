#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include "Image.h"
#include "Niveau.h"
#include <string>
#include <iostream>

enum Direction {BAS, GAUCHE, DROITE, HAUT};

class Personnage
{
private:
    Image image;
    int x;
    int y;
    int tailleCase;
    int skin_x;
    int skin_y;
    Direction direction;
    int animationFrame; // Pour suivre l'image actuelle de l'animation
    int cycleAnimation[4] = {0, 1, 2, 1};
    bool estJoueur;

public:
    Personnage(const Image& img, int posX, int posY, int tailleCaseParam, int skin_x, int skin_y, Direction direction, bool estJoueur=false);
    void dessiner() const;
    void allerDroite(Niveau& niveau);
    void allerGauche(Niveau& niveau);
    void allerHaut(Niveau& niveau);
    void allerBas(Niveau& niveau);
    void posPerso();
    bool bordAtteint(int direction);
    void MettreaJourDirection(Direction dir)
    {
        direction = dir;    // Méthode pour définir la direction
    }
    void avancer(Niveau& niveau);
    bool touche(const Personnage& autre) const;
    void mettreAjourAnimation();

};

#endif // PERSONNAGE_H
