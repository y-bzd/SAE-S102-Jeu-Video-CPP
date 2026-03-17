#include "Personnage.h"
#include "Image.h"
#include "Niveau.h"
#include <iostream>
#include <string>

Personnage::Personnage(const Image& img, int posX, int posY, int tailleCaseParam, int skin_x, int skin_y, Direction directionP, bool estJoueur)
    : image(img), x(posX), y(posY), tailleCase(tailleCaseParam), skin_x(skin_x), skin_y(skin_y), direction(directionP), animationFrame(0), estJoueur(estJoueur)
{
    image.selectionnerRectangle(skin_x*TAILLE_CASE,skin_y*TAILLE_CASE+directionP,16,16);
}
void Personnage::dessiner() const
{
    image.dessiner(x, y);
}

void Personnage::allerDroite(Niveau& niveau)
{
    if (!bordAtteint(DROITE) && niveau.caseEstLibre(x+tailleCase, y))
    {
        x += tailleCase;
        direction = DROITE;
        mettreAjourAnimation();
        if (estJoueur)
        {
            niveau.testerBonusEtPrendre(x,y);
        }

    }
    else
    {
        direction=GAUCHE;
    }
}

void Personnage::allerGauche(Niveau& niveau)
{
    if (!bordAtteint(GAUCHE) && niveau.caseEstLibre(x-tailleCase, y))
    {
        x -= tailleCase;
        direction = GAUCHE;
        mettreAjourAnimation();
        if (estJoueur)
        {
            niveau.testerBonusEtPrendre(x,y);
        }
    }
    else
    {
        direction=DROITE;
    }

}

void Personnage::allerHaut(Niveau& niveau)
{
    direction=HAUT;
    if (!bordAtteint(HAUT) && niveau.caseEstLibre(x, y-tailleCase))
    {
        y -= tailleCase;
        direction=HAUT;
        mettreAjourAnimation();
        if (estJoueur)
        {
            niveau.testerBonusEtPrendre(x,y);
        }
    }
    else
    {
        direction=BAS;
    }
}

void Personnage::allerBas(Niveau& niveau)
{
    if (!bordAtteint(BAS) && niveau.caseEstLibre(x, y+tailleCase))
    {
        y += tailleCase;
        direction=BAS;
        mettreAjourAnimation();
        if (estJoueur)
        {
            niveau.testerBonusEtPrendre(x,y);
        }

    }
    else
    {
        direction=HAUT;
    }

}

bool Personnage::bordAtteint(int direction)
{
    switch (direction)
    {
    case BAS:
        return y >= 7 * tailleCase;
    case GAUCHE:
        return x <= 0;
    case DROITE:
        return x >= 9 * tailleCase;
    case HAUT:
        return y <= 0;
    default:
        return false;
    }
}

void Personnage::avancer(Niveau& niveau)
{
    int nombre = rand() % 4;
    switch (nombre)
    {
    case 0: // bas
        allerBas(niveau);
        break;
    case 1: // gauche
        allerGauche(niveau);
        break;
    case 2: // Droite
        allerDroite(niveau);
        break;
    case 3: // haut
        allerHaut(niveau);
        break;
    }
}

bool Personnage::touche(const Personnage& autre) const
{
    return (x == autre.x && y == autre.y); // Vérifie si les coordonnées sont égales
}

void Personnage::mettreAjourAnimation()
{

    // Passe à l'image suivante dans l'animation
    animationFrame = (animationFrame + 1) % 4;
    int frame_X = skin_x + cycleAnimation[animationFrame];

    // Met à jour le rectangle de sélection de l'image en fonction de la direction
    switch (direction)
    {
    case HAUT:
        image.selectionnerRectangle(frame_X * TAILLE_CASE, (skin_y + 3) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE);
        break;
    case BAS:
        image.selectionnerRectangle(frame_X * TAILLE_CASE, skin_y * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE);
        break;
    case GAUCHE:
        image.selectionnerRectangle(frame_X * TAILLE_CASE, (skin_y + 1) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE);
        break;
    case DROITE:
        image.selectionnerRectangle(frame_X * TAILLE_CASE, (skin_y + 2) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE);
        break;
    }
}
