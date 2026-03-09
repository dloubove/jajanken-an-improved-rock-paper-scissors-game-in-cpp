// Fichier d'en-tête contenant les déclarations pour le jeu "JAJANKEN"

#ifndef JEU_H
#define JEU_H

#include <string>
#include <vector>
#include <tuple>
#include "joueur.h"

using namespace std;

// Nom de la machine (adversaire virtuel)
extern const string MACHINE_NAME;

const int maximum=10;

// structure qui enregistre les scores du joueur et de la machine
struct J{
	string nomJ;
	int scoreJ;
	int scoreM;
};

// Classe principale gérant tout le jeu
class Jeu {
private:
    Joueur* joueurHumain;   // Pointeur vers le joueur humain
    Joueur* joueurIA;  // Pointeur vers le joueur IA (machine)
    J scores[maximum];
    int nbjoueurs=0;
    // 🔹 Lit un entier en s'assurant que l'entrée est valide et dans la plage [min, max]
    int lireEntierSecurise(int min, int max);

    // 🔹 Affiche le sous-menu pour choisir la difficulté du jeu
    int sousMenu();
    
    //	Enregistre les initiales du nom du joueur
    void enregistrerInitiales();
    
    //reinitialise le score
    void reinitialiserScores();
    
    //	Affiche le score du joueur et celui de la machine après chaque action
    void afficherScores();

    // 🔹 Mort subite - Version 1 (3 possibilités)
    void mortSubite1();

    // 🔹 Mort subite - Version 2 (5 possibilités)
    void mortSubite2();

    // 🔹 Mort subite - Version 3 (7 possibilités)
    void mortSubite3();

    // 🔹 Mode facile : Pierre, Papier, Ciseaux
    void modeFacile();

    // 🔹 Mode moyen : Pierre, Ciseaux, Lézard, Feuille, Spock
    void modeMoyen();

    // 🔹 Mode difficile : 7 éléments (extension complète)
    void modeDifficile();

    // 🔹 Enregistre les scores dans le fichier texte
    void enregistrerScore(string nomjoueur, int scorejoueur, int scoremachine);

    // 🔹 Affiche le top 10
    void afficherStats();

public:
    // 🔹 Constructeur
    Jeu();

    // 🔹 Destructeur
    ~Jeu();
        
    //trie les scores
    void triescore();
    
    // 🔹 Affiche le résultat final et passe à l'étape suivante
    void afficherResultat(int niveau);
    
    // fonction qui insere le score d'une personne dans les 10 meilleur
    void insertion(string nomjoueur, int scorejoueur, int scoremachine);

    // 🔹 Menu principal du jeu
    void menuPrincipal();
};

#endif // JEU_H