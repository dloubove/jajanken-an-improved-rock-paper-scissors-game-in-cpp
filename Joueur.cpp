// Fichier d'implémentation pour la classe Joueur

#include "Joueur.h"
#include <iostream>
#include <cstdlib>

using namespace std;

// Constructeur
Joueur::Joueur(string nom, bool estHumain) 
    : nom(nom), estHumain(estHumain), score(0) {
}

// Fait un choix selon le type de joueur (humain ou IA)
int Joueur::faireChoix(int nbOptions) {
    if (estHumain) {
        // Le joueur humain entre son choix (sera géré par Jeu::lireEntierSecurise)
        return -1; // Valeur temporaire, le choix sera lu ailleurs
    } else {
        // L'IA fait un choix aléatoire
        return rand() % nbOptions + 1;
    }
}

// Ajoute un point au score du joueur
void Joueur::ajouterPoint() {
    score++;
}

// Réinitialise le score à 0
void Joueur::reinitialiserScore() {
    score = 0;
}

// Retourne le score actuel
int Joueur::getScore() const {
    return score;
}

// Met le score actuel
void Joueur::setScore(int score) {
    this->score = score;  // ✅ CORRECTION : utiliser this-> pour différencier
}

// Retourne le nom du joueur
string Joueur::getNom() const {
    return nom;
}

// Retourne true si le joueur est humain
bool Joueur::isHumain() const {
    return estHumain;
}

// Modifie le nom du joueur
void Joueur::setNom(const string &nouveauNom) {
    nom = nouveauNom;
}