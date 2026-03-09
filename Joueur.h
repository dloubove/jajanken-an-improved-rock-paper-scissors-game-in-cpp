// Fichier d'en-tête pour la classe Joueur

#ifndef JOUEUR_H
#define JOUEUR_H

#include <string>

using namespace std;

class Joueur {
private:
    string nom;
    int score;
    bool estHumain;  // true = humain, false = IA

public:
    // Constructeur
    Joueur(string nom, bool estHumain);

    // Méthodes pour gérer le choix
    int faireChoix(int nbOptions);

    // Gestion du score
    void ajouterPoint();
    void reinitialiserScore();
    int getScore() const;
    void setScore(int score);

    // Accesseurs
    string getNom() const;
    bool isHumain() const;
    void setNom(const string &nouveauNom);
};

#endif // JOUEUR_H