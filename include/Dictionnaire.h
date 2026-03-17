#ifndef DICTIONNAIRE_H
#define DICTIONNAIRE_H

#include <vector>
#include <string>
#include "tuile.h"

using namespace std;

class Dictionnaire
{
private:
    vector<Tuile> tuiles;

public:
    Dictionnaire(const string& nomFichier);
    void afficher() const;
    bool recherche(const string& nom, Tuile& resultat) const;
};

#endif
