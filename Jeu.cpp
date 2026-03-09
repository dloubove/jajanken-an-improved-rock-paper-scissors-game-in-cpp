// Fichier d'implémentation pour le jeu "JAJANKEN"

#include "Jeu.h"
#include "Joueur.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// Définition des constantes
const string MACHINE_NAME = "Zoro";

// 🔹 Constructeur : initialise les joueurs
Jeu::Jeu() {
    joueurHumain = new Joueur("", true);           // Joueur humain (nom vide par défaut)
    joueurIA = new Joueur(MACHINE_NAME, false);    // Joueur IA (Zoro)
    
    // Initialisation du générateur aléatoire
    srand(time(0));
}

// 🔹 Destructeur : libère la mémoire
Jeu::~Jeu() {
    delete joueurHumain;
    delete joueurIA;
}

// 🔹 Réinitialise les scores des deux joueurs
void Jeu::reinitialiserScores() {
    joueurHumain->setScore(0);// renvoie le score du joueur a 0
    joueurIA->setScore(0); // renvoie le score de la machine a 0
}

// 🔹 Lit un entier en s'assurant que l'entrée est valide et dans la plage [min, max]
int Jeu::lireEntierSecurise(int min, int max) {
    int valeur;
    while (true) {
        // Vérifier si l'entrée est un nombre valide
        if (!(cin >> valeur)) {
            // Erreur de saisie (caractères spéciaux, lettres, etc.)
            cin.clear(); // Réinitialise l'état du flux
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore tout jusqu'à la fin de ligne
            cout << "Entree invalide. Veuillez entrer un nombre entre "
                 << min << " et " << max << " : ";
            continue;
        }
        
        // Vérifier s'il y a des caractères supplémentaires après le nombre
        char next;
        if (cin.get(next)) {
            if (next != '\n') {
                // Il y a des caractères après le nombre
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entree invalide. Veuillez entrer uniquement un nombre entre "
                     << min << " et " << max << " : ";
                continue;
            }
        }
        
        // Vérifier si le nombre est dans la plage
        if (valeur < min || valeur > max) {
            cout << "Nombre hors plage. Entrez un nombre entre " << min
                 << " et " << max << " : ";
            continue;
        }
        
        return valeur; // Entrée correcte → retourne la valeur
    }
}

// 🔹 Affiche le sous-menu pour choisir la difficulté du jeu
int Jeu::sousMenu() {
    cout << "\n **********************************";
    cout << "\n **          SOUS-MENU           **";
    cout << "\n **********************************";
    cout << "\n **   Taper 1 pour Facile        **";
    cout << "\n **   Taper 2 pour Moyen         **";
    cout << "\n **   Taper 3 pour Difficile     **";
    cout << "\n **   Taper 4 pour quitter       **";
    cout << "\n **********************************";
    cout << "\n Votre choix : ";
    return lireEntierSecurise(1, 4);
}

//	Enregistre les initiales du nom du joueur
void Jeu::enregistrerInitiales() {
	cout << "Entrez vos initiales (max 4 caracteres) : ";
    string nom;
    cin >> nom;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Nettoyer le buffer
    // Tronquer le nom du joueur s'il dépasse 4 caractères
    if (nom.size() > 4) nom = nom.substr(0,4);
    joueurHumain->setNom(nom);
}

//	Affiche le score du joueur et celui de la machine après chaque action
void Jeu::afficherScores() {
    	cout << "Score -> " << joueurHumain->getNom() << ": " << joueurHumain->getScore() 
             << " | " << joueurIA->getNom() << ": " << joueurIA->getScore() << endl;
	}

// 🔹 Mort subite - Version 1 (3 possibilités)
void Jeu::mortSubite1() {
    vector<string> elements = {"Pierre", "Papier", "Ciseaux"};
    int r[3][3] = {
        {0, -1, 1},
        {1, 0, -1},
        {-1, 1, 0}
    };

    cout << "\n=== MORT SUBITE (Facile) ===\n";
    cout << "\n **   Taper 1 pour Pierre   **";
    cout << "\n **   Taper 2 pour Papier   **";
    cout << "\n **   Taper 3 pour Ciseau **\n";

    while (true) {
        cout << "Choisissez un nombre entre 1 et 3 : ";
        int choixJ = lireEntierSecurise(1, 3); //verifie si le nombre entre est correct et affecte le choix du joueur
        int choixM = joueurIA->faireChoix(3); //affecte le choix aleatoire de la machine 
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n"; // affiche le choix de la machine

        int resultat = r[choixM - 1][choixJ - 1]; //la variable resultat prends la valeur de l'intersection du choix de la machine et du choix du joueur
        if (resultat == 1) { // si resultat egal a 1 c'est la machine qui gagne
             joueurIA->ajouterPoint(); // mise a jour du score de la machine
            cout << joueurIA->getNom() << " gagne la mort subite !\n";
            // Enregistrer le score même en cas de défaite
            enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
            return;
        } else if (resultat == -1) {//si resultat egal -1 c'est le joueur qui gagne
            joueurHumain->ajouterPoint(); //mise a jour du score du joueur
            cout << joueurHumain->getNom() << " gagne la mort subite !\n";
            cout << "Vous passez au niveau superieur !\n";
            // Continuer au niveau suivant avec le score cumulatif
            modeMoyen();
            return;
        } else { // si resultat egal 0 alors on a l'egalite
            cout << "Égalité ! On recommence.\n";
        }
    }
}

// 🔹 Mort subite - Version 2 (5 possibilités)
void Jeu::mortSubite2() {
    vector<string> elements = {"Pierre", "Ciseaux", "Lezard", "Feuille", "Spock"};
    int r[5][5] = {
        {0, 1, 1, -1, -1},
        {-1, 0, 1, 1, -1},
        {-1, -1, 0, 1, 1},
        {1, -1, -1, 0, 1},
        {1, 1, -1, -1, 0}
    };

    cout << "\n=== MORT SUBITE (Moyen) ===\n";
    cout << "\n **   Taper 1 pour Pierre  **";
    cout << "\n **   Taper 2 pour Ciseau  **";
    cout << "\n **   Taper 3 pour Lezard  **";
    cout << "\n **   Taper 4 pour Feuille **";
    cout << "\n **   Taper 5 pour Spock   **";

    while (true) {
        cout << "Choisissez un nombre entre 1 et 5 : ";
        int choixJ = lireEntierSecurise(1, 5); //verifie si le nombre entre est correct et affecte le choix du joueur
        int choixM = joueurIA->faireChoix(5); //affecte le choix aleatoire de la machine 
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n"; // affiche le choix de la machine

        int resultat = r[choixM - 1][choixJ - 1]; //la variable resultat prends la valeur de l'intersection du choix de la machine et du choix du joueur
        if (resultat == 1) { // si resultat egal a 1 c'est la machine qui gagne
             joueurIA->ajouterPoint(); // mise a jour du score de la machine
            cout << joueurIA->getNom() << " gagne la mort subite !\n";
            // Enregistrer le score même en cas de défaite
            enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
            return;
        } else if (resultat == -1) {//si resultat egal -1 c'est le joueur qui gagne
            joueurHumain->ajouterPoint(); //mise a jour du score du joueur
            cout << joueurHumain->getNom() << " gagne la mort subite !\n";
            cout << "Vous passez au niveau superieur !\n";
            // Continuer au niveau suivant avec le score cumulatif
            modeDifficile();
            return;
        } else { // si resultat egal 0 alors on a l'egalite
            cout << "Égalité ! On recommence.\n";
        }
    }
}

// 🔹 Mort subite - Version 3 (7 possibilités)
void Jeu::mortSubite3() {
    vector<string> elements = {"Pierre", "Feu", "Ciseaux", "Eponge", "Papier", "Air", "Eau"};
    int r[7][7] = {
        {0, 1, 1, 1, -1, -1, -1},
        {-1, 0, 1, 1, 1, -1, -1},
        {-1, -1, 0, 1, 1, 1, -1},
        {-1, -1, -1, 0, 1, 1, 1},
        {1, -1, -1, -1, 0, 1, 1},
        {1, 1, -1, -1, -1, 0, 1},
        {1, 1, 1, -1, -1, -1, 0}
    };

    cout << "\n=== MORT SUBITE (Difficile) ===\n";
    cout << "\n **   Taper 1 pour Pierre      **";
    cout << "\n **   Taper 2 pour Feu         **";
    cout << "\n **   Taper 3 pour Ciseau      **";
    cout << "\n **   Taper 4 pour Eponge      **";
    cout << "\n **   Taper 5 pour Papier      **";
    cout << "\n **   Taper 6 pour Air         **";
    cout << "\n **   Taper 7 pour Eau         **";

    while (true) {
        cout << "\nChoisissez un nombre entre 1 et 7 : ";
        int choixJ = lireEntierSecurise(1, 7); //verifie si le nombre entre est correct et affecte le choix du joueur
        int choixM = joueurIA->faireChoix(7); //affecte le choix aleatoire de la machine 
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n"; // affiche le choix de la machine

        int resultat = r[choixM - 1][choixJ - 1]; //la variable resultat prends la valeur de l'intersection du choix de la machine et du choix du joueur
        if (resultat == 1) { // si resultat egal a 1 c'est la machine qui gagne
            joueurIA->ajouterPoint(); // mise a jour du score de la machine
            cout << joueurIA->getNom() << " gagne la mort subite !\n";
            // Enregistrer le score même en cas de défaite
            enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
            return;
        } else if (resultat == -1) { // si resultat egal a -1 alors le joueur a gagne
            joueurHumain->ajouterPoint();  //mise jour du score du joueur
            cout << "\n*** FELICITATIONS " << joueurHumain->getNom() << " ! ***\n";
            cout << "Vous avez gagne la mort subite finale !\n";
            cout << "Vous etes le GRAND GAGNANT du jeu !\n";
            cout << "\nScore total final : " << joueurHumain->getNom() << " " << joueurHumain->getScore()
                 << " - " << joueurIA->getNom() << " " << joueurIA->getScore() << "\n";
            enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
            return;
        } else { //si resultat egal a 0 alors il y'a egalite
            cout << "Égalité ! On recommence.\n";
        }
    }
}

// 🔹 Mode facile : Pierre, Papier, Ciseaux
void Jeu::modeFacile() {
    
    vector<string> elements = {"Pierre", "Papier", "Ciseaux"};
    int regles[3][3] = {{0,-1,1},{1,0,-1},{-1,1,0}};

    // 10 actions
    for (int i = 1; i <= 10; i++) {
        // Affichage du menu du mode facile
        cout << "\n **********************************";
        cout << "\n ********* MODE FACILE ************";
        cout << "\n **********************************";
        cout << "\n **   Taper 1 pour Pierre        **";
        cout << "\n **   Taper 2 pour Papier        **";
        cout << "\n **   Taper 3 pour Ciseau      **\n";
        cout << "\nAction " << i << "\n";
        cout << "Votre choix (1-3) : ";
        int choixJ = lireEntierSecurise(1, 3); // affectation du choix du joueur
        int choixM = joueurIA->faireChoix(3); // affectation du choix de la machine
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n"; // affichage choix de la machine
        // meme principe que pour les mort subite
        int resultat = regles[choixM - 1][choixJ - 1];
        if (resultat == 1) { 
            joueurIA->ajouterPoint(); 
            cout << joueurIA->getNom() << " gagne cette manche !\n"; 
        }
        else if (resultat == -1) { 
            joueurHumain->ajouterPoint(); 
            cout << joueurHumain->getNom() << " gagne cette manche !\n"; 
        }
        else cout << "Egalite !\n";
        
		afficherScores();
    }

    afficherResultat(1);
}

// 🔹 Mode moyen : Pierre, Ciseaux, Lézard, Feuille, Spock
void Jeu::modeMoyen() {
    vector<string> elements = {"Pierre","Ciseaux","Lezard","Feuille","Spock"};
    int regles[5][5] = {
        {0,1,1,-1,-1},
        {-1,0,1,1,-1},
        {-1,-1,0,1,1},
        {1,-1,-1,0,1},
        {1,1,-1,-1,0}
    };

    // Affiche les options
    cout << "\n **********************************";
    cout << "\n *********** MODE MOYEN ***********";
    cout << "\n **********************************";
    cout << "\n **   Taper 1 pour Pierre        **";
    cout << "\n **   Taper 2 pour Ciseau        **";
    cout << "\n **   Taper 3 pour Lezard        **";
    cout << "\n **   Taper 4 pour Feuille       **";
    cout << "\n **   Taper 5 pour Spock         **";
//meme principe que le mode facile
    for (int i = 1; i <= 10; i++) {
        cout << "\nAction " << i << "\n";
        cout << "Votre choix (1-5) : ";
        int choixJ = lireEntierSecurise(1,5);
        int choixM = joueurIA->faireChoix(5);
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n";

        int resultat = regles[choixM - 1][choixJ - 1];
        if (resultat == 1) { 
            joueurIA->ajouterPoint(); 
            cout << joueurIA->getNom() << " gagne cette manche !\n"; 
        }
        else if (resultat == -1) { 
            joueurHumain->ajouterPoint(); 
            cout << joueurHumain->getNom() << " gagne cette manche !\n"; 
        }
        else cout << "Egalite !\n";

       afficherScores();
    }

    afficherResultat(2);
}

// 🔹 Mode difficile : 7 éléments (extension complète)
void Jeu::modeDifficile() {
    vector<string> elements = {"Pierre","Feu","Ciseaux","Eponge","Papier","Air","Eau"};
    int regles[7][7] = {
        {0,1,1,1,-1,-1,-1},
        {-1,0,1,1,1,-1,-1},
        {-1,-1,0,1,1,1,-1},
        {-1,-1,-1,0,1,1,1},
        {1,-1,-1,-1,0,1,1},
        {1,1,-1,-1,-1,0,1},
        {1,1,1,-1,-1,-1,0}
    };

    // Menu du mode difficile
    cout << "\n **********************************";
    cout << "\n *********** MODE DIFFICILE *******";
    cout << "\n **********************************";
    cout << "\n **   Taper 1 pour Pierre        **";
    cout << "\n **   Taper 2 pour Feu           **";
    cout << "\n **   Taper 3 pour Ciseau        **";
    cout << "\n **   Taper 4 pour Eponge        **";
    cout << "\n **   Taper 5 pour Papier        **";
    cout << "\n **   Taper 6 pour Air           **";
    cout << "\n **   Taper 7 pour Eau           **";
//meme principe que le mode facile
    for (int i = 1; i <= 10; i++) {
        cout << "\nAction " << i << "\n";
        cout << "Votre choix (1-7) : ";
        int choixJ = lireEntierSecurise(1,7);
        int choixM = joueurIA->faireChoix(7);
        cout << joueurIA->getNom() << " choisit : " << elements[choixM - 1] << "\n";

        int resultat = regles[choixM - 1][choixJ - 1];
        if (resultat == 1) { 
            joueurIA->ajouterPoint(); 
            cout << joueurIA->getNom() << " gagne cette manche !\n"; 
        }
        else if (resultat == -1) { 
            joueurHumain->ajouterPoint(); 
            cout << joueurHumain->getNom() << " gagne cette manche !\n"; 
        }
        else cout << "Egalite !\n";

        afficherScores();
    }

    afficherResultat(3);
}

// 🔹 Affiche le résultat final et passe à l'étape suivante
void Jeu::afficherResultat(int niveau) {
    cout << "\nResultat final du niveau : " << joueurHumain->getNom() << " " << joueurHumain->getScore()
         << " - " << joueurIA->getNom() << " " << joueurIA->getScore() << "\n";

    if (joueurHumain->getScore() > joueurIA->getScore()) {
        cout << "Bravo " << joueurHumain->getNom() << " ! Vous passez au niveau superieur.\n";
        
        // Passer au niveau suivant SANS réinitialiser les scores (score cumulatif)
        if (niveau == 1) modeMoyen();
        else if (niveau == 2) modeDifficile();
        else {
            // Fin du jeu - enregistrer le score total final
            cout << "Vous etes le grand gagnant !\n";
            cout << "\nScore total final : " << joueurHumain->getNom() << " " << joueurHumain->getScore()
                 << " - " << joueurIA->getNom() << " " << joueurIA->getScore() << "\n";
            enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
        }
    } else if (joueurHumain->getScore() == joueurIA->getScore()) { // en cas d'egalite passer a la mort subite selon le niveau
        cout << "Egalite ! Mort subite...\n";
        if (niveau == 1) mortSubite1();
        else if (niveau == 2) mortSubite2();
        else mortSubite3();
    } else {
        // Défaite - enregistrer le score total obtenu jusqu'ici
        cout << joueurIA->getNom() << " a gagne cette fois.\n";
        cout << "\nScore total final : " << joueurHumain->getNom() << " " << joueurHumain->getScore()
             << " - " << joueurIA->getNom() << " " << joueurIA->getScore() << "\n";
        enregistrerScore(joueurHumain->getNom(), joueurHumain->getScore(), joueurIA->getScore());
    }
}

// fonction qui insere le score d'une personne dans les 10 meilleur
void Jeu::insertion(string nomjoueur, int scorejoueur, int scoremachine) {
	// Trouver la position d'insertion (ordre décroissant)
	int i = maximum-2;
	while (i >= 0 && scores[i].scoreJ < scorejoueur) {
		scores[i+1].scoreJ = scores[i].scoreJ; // Décale vers la droite
		i--;
	}

	// Insère le nouveau joueur
	scores[i+1].nomJ = nomjoueur; // insertion du nom
	scores[i+1].scoreJ = scorejoueur; //insertion du score du joueur
	scores[i+1].scoreM = scoremachine; //insertion du score de la machine
}

//fonction qui trie les scores.
void Jeu::triescore() {
	int i, j, x, y;
	string z;
	//pour chaque element du tableau a partir du 2e
	for(i=1; i<nbjoueurs; i++) { //on conserve les donnees de l'indice
		x=scores[i].scoreJ;
		y=scores[i].scoreM;
		z=scores[i].nomJ;
		j=i;
		while(scores[j-1].scoreJ<x && j>0) { // on compare avec l'indice precedent et on classe par ordre decroissant
			scores[j].scoreJ=scores[j-1].scoreJ;
			scores[j-1].scoreJ=x;
			scores[j].scoreM=scores[j-1].scoreM;
			scores[j-1].scoreM=y;
			scores[j].nomJ=scores[j-1].nomJ;
			scores[j-1].nomJ=z;
			j--;
		}
	}
}

// 🔹 Enregistre les scores
void Jeu::enregistrerScore(string nomjoueur, int scorejoueur, int scoremachine) {
	if (nbjoueurs < maximum) { // si le tableau n'est pas plein 
	//le nom du joueur son score et le scores de la machine sont ajoute
		scores[nbjoueurs].scoreJ = scorejoueur;
		scores[nbjoueurs].nomJ=nomjoueur;
		scores[nbjoueurs].scoreM=scoremachine;
		//puis le tableau est trie
		triescore();
		nbjoueurs++;//et le nombre de joueurs est incremente
	} else {//si le tableau est plein
		if(scorejoueur>scores[maximum].scoreJ) { // si le sc ore du joueur est plus grand que le dernier score
			insertion(nomjoueur, scorejoueur, scoremachine); //alors on insere le joueur au tableau
		}
	}
}

// 🔹 Affiche le top 10
void Jeu::afficherStats() {
	triescore(); //trie du tableau;
 	cout << "\n***Statistiques du jeu***\n";
	if(nbjoueurs==0) { //cas ou il n'y a pas de joueur enregister
		cout << "Aucun score enregistre pour le moment.\n";
		return;
	} 
    for (int i=0; i<nbjoueurs; i++) { //affichage des joueurs enregister
		cout << i+1<<" - "<<scores[i].nomJ<<" -("<<scores[i].scoreJ<<" : " <<scores[i].scoreM<<")- "<<joueurIA->getNom()<<"\n";
	}
}

// 🔹 Menu principal du jeu
void Jeu::menuPrincipal() {
    int choix;
    do {
        cout << "\n **********************************";
        cout << "\n **           JAJANKEN           **";
        cout << "\n **********************************";
        cout << "\n **   Taper 1 pour jouer         **";
        cout << "\n **   Taper 2 pour les stats     **";
        cout << "\n **   Taper 3 pour fermer le jeu **";
        cout << "\n **********************************";
        cout << "\n Votre choix : ";
        choix = lireEntierSecurise(1,3);

        switch (choix) {
            case 1: {
                int niveau = sousMenu();
                if (niveau == 4) break;
                
                // Réinitialiser les scores avant de commencer une nouvelle partie
                reinitialiserScores();
                
                enregistrerInitiales();
                
                // Lancer le mode choisi
                if (niveau == 1) modeFacile();
                else if (niveau == 2) modeMoyen();
                else modeDifficile();
                
                // Réinitialiser les scores à la fin pour la prochaine partie
                reinitialiserScores();
                break;
            }
            case 2:
                afficherStats();
                break;
            case 3:
                cout << "Merci d'avoir joue !\n";
                break;
        }
    } while (choix != 3);
}