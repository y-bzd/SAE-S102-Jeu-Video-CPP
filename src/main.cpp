#include <vector>

#include "Moteur.h"
#include "Image.h"
#include "Personnage.h"
#include "Dictionnaire.h"
#include "Niveau.h"
using namespace std;

int main(int, char**) // Version special du main, ne pas modifier
{
    // Initialisation du jeu
    Moteur moteur("Mon super jeu vidéo");

    // TODO: charger images, creer personnages, etc.

    //Fond vert;
    Image fond;
    Image Personnage1;
    Image ennemi1;
    Image ennemi2;
    Image coffre_ferme;
    Image coffre_ouvert;

    try
    {
        fond = Image(moteur,"assets/fond.png");
        Personnage1 = Image(moteur,"assets/personnages.png");
        ennemi1 = Image(moteur,"assets/personnages.png");
        ennemi2 = Image(moteur,"assets/personnages.png");
        coffre_ferme = Image(moteur,"assets/coffre_ferme.png");
        coffre_ouvert = Image(moteur,"assets/coffre_ouvert.png");
    }
    catch(runtime_error &e)
    {
        cerr<<"Erreur : "<<e.what()<<endl;
    }

    Image gameover(moteur,"assets/gameover.png");
    Image bravo(moteur,"assets/bravo.png");


    //Personnage
    Personnage chevalier(Personnage1,TAILLE_CASE,2*TAILLE_CASE,16,3,0,BAS,true);

    //Ennemis
    Personnage squelette(ennemi1,5*TAILLE_CASE,TAILLE_CASE,16,9,0,BAS,false);
    squelette.MettreaJourDirection(BAS);

    Personnage mob(ennemi2,TAILLE_CASE,5*TAILLE_CASE,16,0,4,DROITE,false);
    mob.MettreaJourDirection(DROITE);

    //Dictionnaire
    Dictionnaire dictionnaire("assets/dictionnaire.txt");
    cout << "Contenu du dictionnaire :" << endl;
    dictionnaire.afficher();
    try
    {

        ///Question 8 : C'est une recherche séquentielle
        //Tests de recherche
        Tuile resultat("", 0, 0, "");
        if (dictionnaire.recherche("Puits", resultat))
        {
            cout << "Puits trouve : ";
            resultat.afficher();
        }
        else
        {
            cout << "Puits non trouve." << endl;
        }

        if (dictionnaire.recherche("ObjetInexistant", resultat))
        {
            cout << "ObjetInexistant trouve (erreur) : ";
            resultat.afficher();
        }
        else
        {
            cout << "ObjetInexistant non trouve." << endl;
        }
    }
    catch (const exception& e)
    {
        cerr << "Erreur : " << e.what() << endl;
    }

    // Créer le niveau
    Image imageObjets(moteur, "assets/objets.png");
    Niveau niveau(imageObjets, "assets/niveau1.txt", dictionnaire);

    cout << "Le nombre de bonus est : "<< niveau.getNbBonus()<<endl;

    bool gagne = false;
    bool perdu = false;
    bool ferme = false;
    bool quitter = false;
    // Boucle de jeu, appelee a chaque fois que l'ecran doit etre mis a jour
    // (en general, 60 fois par seconde)
    while (!quitter)
    {
        // I. Gestion des evenements
        Evenement evenement = moteur.evenementRecu();
        while (evenement != AUCUN)
        {
            switch (evenement)
            {
            // QUITTER = croix de la fenetre ou Echap
            case QUITTER_APPUYE:
                quitter = true;
                break;
            // TODO: gerer les autres evenements
            case ESPACE_APPUYE:
                if (ferme)
                {
                    ferme = false;
                }
                else
                {
                    ferme = true;
                }
                break;
            case HAUT_APPUYE:
                chevalier.allerHaut(niveau);
                break;
            case DROITE_APPUYE:
                chevalier.allerDroite(niveau);
                break;
            case GAUCHE_APPUYE:
                chevalier.allerGauche(niveau);
                break;
            case BAS_APPUYE:
                chevalier.allerBas(niveau);
                break;
            default:
                break;
            }

            evenement = moteur.evenementRecu();
        }

        // II. Mise à jour de l'état du jeu


        if (chevalier.touche(squelette) || chevalier.touche(mob))
        {
            perdu = true;
            moteur.attendre(1);
            quitter = true;
        }

        // TODO: faire bouger vos personnages, etc.

        if (moteur.animationsAmettreAjour())
        {
            squelette.avancer(niveau);
            mob.avancer(niveau);
            squelette.mettreAjourAnimation();
            mob.mettreAjourAnimation();
        }

        // III. Generation de l'image à afficher

        moteur.initialiserRendu(); // efface ce qui avait ete affiche precedemment et reinitalise en ecran noir

        try
        {
            niveau.dessiner();
        }
        catch (const runtime_error& e)
        {
            cerr << e.what() << endl;
        }

        if (!ferme)
        {
            coffre_ferme.dessiner(TAILLE_CASE,TAILLE_CASE);
        }
        else
        {
            coffre_ouvert.dessiner(TAILLE_CASE,TAILLE_CASE);
        }

        // TODO: afficher vos personnages, objets, etc.

        chevalier.dessiner();

        squelette.dessiner();

        mob.dessiner();

        if (niveau.gagne())
        {
            moteur.attendre(1);
            gagne = true;
            quitter=true;
            cout<< "Vous avez gagne"<<endl;
        }

    if (perdu)
      gameover.dessiner(LARGEUR_FENETRE / 2 - gameover.getLargeur() / 2,
                        HAUTEUR_FENETRE / 2 - gameover.getHauteur() / 2);
    else if (gagne)
      bravo.dessiner(LARGEUR_FENETRE / 2 - gameover.getLargeur() / 2,
                     HAUTEUR_FENETRE / 2 - gameover.getHauteur() / 2);

        /*
          Affiche l'image en se cadencant sur la frequence de
          rafraichissement de l'ecran (donc va en general mettre le
          programme en pause jusqu'a ce que l'ecran soit rafraichi). En
          general, 60 images fois par seconde, mais ca peut dependre du
          materiel
        */
        moteur.finaliserRendu();

    }


    return 0;
}
