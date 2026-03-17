#ifndef NIVEAU_H
#define NIVEAU_H

#include <vector>
#include <string>
#include "Objet.h"
#include "Dictionnaire.h"
#include "Image.h"

using namespace std;


class Niveau
{
private:
    vector<Objet> objets;
    int NbBonus;

public:
    Niveau(const Image& img, const string& nomDuFichier, const Dictionnaire& dictionnaire);

    void dessiner() const;
    bool caseEstLibre(int _x, int _y) const;
    int getNbBonus() const;
    void testerBonusEtPrendre(int x, int y);
    bool gagne() const;
};

#endif // NIVEAU_H
