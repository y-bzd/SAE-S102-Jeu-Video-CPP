#include "tuile.h"
#include <iostream>

using namespace std;

Tuile::Tuile(const string& nom, int x, int y, const string& propriete)
    : nom(nom), x(x), y(y), propriete(propriete) {}

void Tuile::afficher() const
{
    cout << nom << ": x=" << x << ", y=" << y << ", " << propriete << endl;
}
