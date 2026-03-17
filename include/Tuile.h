#ifndef TUILE_H
#define TUILE_H

#include <string>

using namespace std;

class Tuile
{
private:
    string nom;
    int x;
    int y;
    string propriete;

public:
    Tuile(const string& nom, int x, int y, const string& propriete);
    void afficher() const;
    string getNom() const
    {
        return nom;
    }
    int getPosX() const
    {
        return x;
    }
    int getPosY() const
    {
        return y;
    }
    string getPropriete() const
    {
        return propriete;
    }
};

#endif
