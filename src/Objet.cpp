#include "Objet.h"
#include <stdexcept>

using namespace std;


Objet::Objet(const Image& img, const string& nomObjet, const Dictionnaire& dictionnaire, int x, int y)
    : _image(img), _posX(x), _posY(y)
{
    Tuile resultat("", 0, 0, "");

    // Recherche de l'objet dans le dictionnaire
    if (dictionnaire.recherche(nomObjet, resultat))
    {
        _propriete = resultat.getPropriete(); // Stocker la propriété
        _skin_x = resultat.getPosX(); // Coordonnée X dans la feuille de sprites
        _skin_y = resultat.getPosY(); // Coordonnée Y dans la feuille de sprites

        // Sélectionner le bon rectangle dans l'image
        _image.selectionnerRectangle(_skin_x * 16, _skin_y * 16, 16, 16); // Ajustez les dimensions si nécessaire
    }
    else
    {
        throw runtime_error("Objet non trouvé dans le dictionnaire : " + nomObjet);
    }
}

void Objet::dessiner() const
{
    _image.dessiner(_posX, _posY); // Dessine l'image à la position spécifiée
}

int Objet::getPosX() const
{
    return _posX;
}

int Objet::getPosY() const
{
    return _posY;
}

const string& Objet::getPropriete() const
{
    return _propriete;
}

void Objet::cacher()
{
    _propriete="cache";
}
