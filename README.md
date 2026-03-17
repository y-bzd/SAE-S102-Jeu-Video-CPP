# 🎮 Projet S102 : Jeu Vidéo 2D (C++ & SDL2)

**Auteur :** Youcef BOUZID
**Technologies :** C++, SDL2, SDL2_image
**Environnement :** Code::Blocks / Makefile

## 📝 Présentation
Ce projet est un jeu vidéo 2D développé de A à Z en C++ en utilisant la bibliothèque graphique matérielle **SDL2**. Réalisé dans le cadre de la SAE S1.02 du BUT Informatique, il repose sur un moteur de jeu personnalisé gérant le rendu par tuiles (tilemapping), les collisions, et les interactions avec les objets du décor.

## ⚙️ Fonctionnalités Techniques
* **Moteur de jeu sur mesure :** Gestion stricte de la boucle de jeu (Game Loop), du framerate et des événements clavier/souris.
* **Architecture Orientée Objet :** Séparation claire entre les entités (`Personnage`, `Objet`, `Tuile`) et la logique (`Moteur`, `Niveau`).
* **Système de Niveaux Dynamique :** Chargement et interprétation de niveaux à partir de fichiers textes extérieurs (`assets/niveau1.txt`).
* **Rendu Graphique :** Découpage et affichage de spritesheets complexes (`personnages.png`, `objets.png`) via `SDL2_image`.
* **Mécanique de jeu :** Intégration d'un système de validation textuelle via un `dictionnaire.txt`, gestion des animations (coffres ouverts/fermés, game over).

## 🚀 Comment ouvrir et tester le projet

L'ensemble des bibliothèques nécessaires (fichiers `include` et `lib` de la SDL2) est déjà préconfiguré et inclus dans le dépôt pour faciliter le lancement.

### Option 1 : Avec Code::Blocks (Recommandée sous Windows)
1. Clonez ou téléchargez ce dépôt sur votre ordinateur.
2. Ouvrez l'IDE **Code::Blocks**.
3. Cliquez sur `File` > `Open...` et sélectionnez le fichier de projet **`s102.cbp`** situé à la racine.
4. Cliquez sur le bouton `Build and run` (l'engrenage avec la flèche verte) pour compiler et lancer le jeu.

### Option 2 : Via le Terminal (Makefile)
Un fichier `Makefile` est fourni pour les utilisateurs d'environnements Linux, MacOS ou MinGW.
1. Ouvrez un terminal dans le dossier racine du projet.
2. Exécutez la commande `make` pour compiler les sources.
3. Lancez l'exécutable généré situé dans le dossier `bin/`.