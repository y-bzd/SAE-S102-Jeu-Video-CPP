#include "Niveau.h"
#include <fstream>
#include <stdexcept>

Niveau::Niveau(const Image& img, const string& nomFichier, const Dictionnaire& dictionnaire)
    :NbBonus(0)
{
    ifstream fichier(nomFichier);
    if (!fichier)
    {
        throw runtime_error("Impossible d'ouvrir le fichier : " + nomFichier);
    }

    int nombreObjets;
    fichier >> nombreObjets;

    for (int i = 0; i < nombreObjets; ++i)
    {
        string nomObjet;
        int posX, posY;

        fichier >> nomObjet >> posX >> posY;

        // Multiplie les positions par la taille d'une case
        posX *= TAILLE_CASE;
        posY *= TAILLE_CASE;

        // Crée un objet avec les données extraites
        Objet objet(img, nomObjet, dictionnaire, posX, posY);

        // Ajoute cet objet au vecteur
        objets.push_back(objet);
        if (objet.getPropriete() == "bonus")
        {
            ++NbBonus; // Incrémente le compteur si c'est un bonus
        }
    }
}

void Niveau::dessiner() const
{
    for (int i = 0; i < objets.size(); ++i)
    {
        if (objets[i].getPropriete()!="cache")
            objets[i].dessiner();
    }
}

bool Niveau::caseEstLibre(int _x, int _y) const
{
    for (int i=0; i < objets.size(); ++i)
    {
        if (objets[i].getPropriete() == "solide")
        {
            if (objets[i].getPosX() == _x && objets[i].getPosY() == _y)
            {
                return false;
            }
        }
    }
    return true;
}

int Niveau::getNbBonus() const
{
    return NbBonus;
}

void Niveau::testerBonusEtPrendre(int x, int y)
{
    for (int i=0; i < objets.size(); ++i)
    {
        if (objets[i].getPropriete() == "bonus")
        {
            if (objets[i].getPosX() == x && objets[i].getPosY() == y)
            {
                --NbBonus;
                objets[i].cacher();
            }
        }
    }
}

bool Niveau::gagne() const
{
    return (NbBonus==0);
}
