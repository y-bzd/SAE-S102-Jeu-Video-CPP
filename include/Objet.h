#ifndef OBJET_H
#define OBJET_H

#include <string>
#include "Image.h"
#include "Dictionnaire.h"

using namespace std;

class Objet
{
private:
    Image _image;
    int _posX;    // Coordonnée X dans le niveau
    int _posY;    // Coordonnée Y dans le niveau
    string _propriete; // Propriété de l'objet
    int _skin_x; // Coordonnée X dans la feuille de sprites
    int _skin_y; // Coordonnée Y dans la feuille de sprites

public:
    Objet(const Image& img, const string& nomObjet, const Dictionnaire& dictionnaire, int x, int y);

    void dessiner() const;

    int getPosX() const;
    int getPosY() const;
    const string& getPropriete() const;
    void cacher();
};

#endif // OBJET_H
