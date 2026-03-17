#include "dictionnaire.h"
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

Dictionnaire::Dictionnaire(const string& nomFichier)
{
    ifstream fichier(nomFichier);
    if (!fichier)
    {
        throw runtime_error("Impossible d'ouvrir le fichier " + nomFichier);
    }

    int nbElements;
    fichier >> nbElements;
    fichier.ignore();

    for (int i = 0; i < nbElements; ++i)
    {
        string nom, propriete;
        int x, y;

        // Lire le nom
        fichier >> nom;
        // Lire x et y
        fichier >> x >> y;
        // Ignorer l'espace avant la propriété et lire le reste de la ligne
        fichier.ignore(); // Consommer l'espace ou le retour à la ligne
        getline(fichier, propriete);

        // Ajouter directement dans le vecteur
        tuiles.push_back(Tuile(nom, x, y, propriete));
    }

    if (tuiles.size() != nbElements)
    {
        throw runtime_error("Nombre d'éléments incorrect dans le fichier");
    }
}


void Dictionnaire::afficher() const
{
    for (int i=0; i<tuiles.size(); ++i)
    {
        tuiles[i].afficher();
    }
}

bool Dictionnaire::recherche(const string& nom, Tuile& resultat) const
{
    for (int i=0; i<tuiles.size(); ++i)
    {
        if (tuiles[i].getNom() == nom)
        {
            resultat = tuiles[i];
            return true;
        }
    }
    return false;
}
