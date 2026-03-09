# 🎮 JAJANKEN - Jeu de Pierre-Papier-Ciseaux Étendu

## 📋 Description du projet

**JAJANKEN** est un jeu de Pierre-Papier-Ciseaux en C++ avec trois niveaux de difficulté croissante. Le joueur affronte une IA nommée "Zoro" dans des parties de 10 manches, avec possibilité de progression entre les niveaux.

### Caractéristiques principales :
- ✅ **3 modes de jeu** : Facile (3 éléments), Moyen (5 éléments), Difficile (7 éléments)
- ✅ **Système de progression** : passez au niveau supérieur en gagnant
- ✅ **Mort subite** : en cas d'égalité, départage jusqu'à victoire
- ✅ **Système de scores** : sauvegarde et affichage du Top 10
- ✅ **Architecture POO** : code modulaire et extensible

---

## 🗂️ Structure du projet

```
JAJANKEN/
│
├── joueur.h              # Déclarations de la classe Joueur
├── joueur.cpp            # Implémentation de la classe Joueur
├── jeu.h                 # Déclarations de la classe Jeu
├── jeu.cpp               # Implémentation de la classe Jeu
├── main.cpp              # Point d'entrée du programme
└── DOC_JAJAKEN.md             # Ce fichier
```

---

## 🏗️ Architecture

### **Classe `Joueur`** (`joueur.h` / `joueur.cpp`)

Gère les données et actions d'un joueur (humain ou IA).

#### Attributs privés :
- `string nom` : Nom ou initiales du joueur
- `int score` : Score actuel du joueur
- `bool estHumain` : Type de joueur (true = humain, false = IA)

#### Méthodes publiques :
| Méthode | Description |
|---------|-------------|
| `Joueur(string, bool)` | Constructeur : initialise nom et type |
| `int faireChoix(int)` | Génère un choix (aléatoire pour IA) |
| `void ajouterPoint()` | Incrémente le score de 1 |
| `void reinitialiserScore()` | Remet le score à 0 |
| `int getScore() const` | Retourne le score actuel |
| `string getNom() const` | Retourne le nom du joueur |
| `bool isHumain() const` | Vérifie si le joueur est humain |
| `void setNom(const string&)` | Modifie le nom du joueur |

---

### **Classe `Jeu`** (`jeu.h` / `jeu.cpp`)

Gère la logique du jeu, les menus et les interactions.

#### Attributs privés :
- `Joueur* joueurHumain` : Pointeur vers le joueur humain
- `Joueur* joueurIA` : Pointeur vers l'IA (Zoro)
- `int nbjoueurs` : nombres de joueurs enregistrer ayant jouer une partie ( se limite a 10)
- `J scores[maximum]` : tableau de types stucture qui stocke le nom du joueur son score et le score de la machine

#### Méthodes privées principales :

**Gestion de l'interface :**
- `int lireEntierSecurise(int min, int max)` : Saisie sécurisée avec validation
- `int sousMenu()` : Affiche le menu de sélection de difficulté

**Modes de jeu :**
- `void modeFacile()` : Pierre, Papier, Ciseaux (3 options)
- `void modeMoyen()` : Pierre, Ciseaux, Lézard, Feuille, Spock (5 options)
- `void modeDifficile()` : Pierre, Feu, Ciseaux, Éponge, Papier, Air, Eau (7 options)

**Mort subite :**
- `void mortSubite1()` : Version facile (3 options)
- `void mortSubite2()` : Version moyenne (5 options)
- `void mortSubite3()` : Version difficile (7 options)

**Gestion du tableau :**
- `void triescore()` : permet de trier le tableau dans l'odre decroissant
- `void insertion(string nomjoueur, int scorejoueur, int scoremachine)` : permet d'inserer une valeur dans le tableau lorsqu'elle fait parti du top 10

**Gestion des résultats :**
- `void afficherResultat(int niveau)` : Affiche le résultat et gère la progression
- `void enregistrerScore(...)` : Sauvegarde les scores dans le tableau de typ
- `void afficherStats()` : Affiche le classement Top 10

#### Méthodes publiques :
- `Jeu()` : Constructeur (initialise les joueurs)
- `~Jeu()` : Destructeur (libère la mémoire)
- `void menuPrincipal()` : Menu principal du jeu

---

## 🎯 Règles du jeu

### **Mode Facile** (3 éléments)
```
Pierre bat Ciseaux
Papier bat Pierre
Ciseaux bat Papier
```

### **Mode Moyen** (5 éléments)
```
Pierre bat Ciseaux et Lézard
Ciseaux bat Lézard et Feuille
Lézard bat Feuille et Spock
Feuille bat Pierre et Spock
Spock bat Pierre et Ciseaux
```

### **Mode Difficile** (7 éléments)
```
Pierre bat Feu, Ciseaux, Éponge
Feu bat Ciseaux, Éponge, Papier
Ciseaux bat Éponge, Papier, Air
Éponge bat Papier, Air, Eau
Papier bat Air, Eau, Pierre
Air bat Eau, Pierre, Feu
Eau bat Pierre, Feu, Ciseaux
```

### **Système de progression**
1. Chaque partie = **10 manches**
2. **Victoire** → Passage au niveau supérieur
3. **Égalité** → Mort subite (manches jusqu'à départage)
4. **Défaite** → Retour au menu principal

---

## 🚀 Compilation et Exécution

### **Prérequis**
- Compilateur C++ (g++, clang++, etc.)
- Standard C++11 ou supérieur

### **Compilation**

#### Linux / macOS :
```bash
g++ -o jajanken joueur.cpp jeu.cpp main.cpp -std=c++11
./jajanken
```

#### Windows (MinGW) :
```bash
g++ -o jajanken.exe joueur.cpp jeu.cpp main.cpp -std=c++11
jajanken.exe
```

#### Avec Makefile (optionnel) :
```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = jajanken
OBJS = joueur.o jeu.o main.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

joueur.o: joueur.cpp joueur.h
	$(CXX) $(CXXFLAGS) -c joueur.cpp

jeu.o: jeu.cpp jeu.h joueur.h
	$(CXX) $(CXXFLAGS) -c jeu.cpp

main.o: main.cpp jeu.h joueur.h
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f $(OBJS) $(TARGET)
```

Puis :
```bash
make
./jajanken
```

---

## 📊 Système de scores

### **Format du fichier `scores.txt`**
```
Position NOM SCORE_JOUEUR SCORE_ZORO NOM_MACHINE
```

**Exemple :**
```
1- ALEX (10 - 7) Zoro
2- MARY (8 - 7) Zoro
3- emma (5 - 7) Zoro
```

### **Fonctionnalités**
- ✅ Sauvegarde automatique après partie victoire ou defaite
- ✅ Tri par score décroissant
- ✅ Conservation du Top 10 uniquement
- ✅ Affichage formaté dans le menu statistiques

---

## 🎮 Utilisation

### **Menu principal**
```
**********************************
**           JAJANKEN           **
**********************************
**   Taper 1 pour jouer         **
**   Taper 2 pour les stats     **
**   Taper 3 pour fermer le jeu **
**********************************
```

### **Sous-menu (sélection de difficulté)**
```
**********************************
**          SOUS-MENU           **
**********************************
**   Taper 1 pour Facile        **
**   Taper 2 pour Moyen         **
**   Taper 3 pour Difficile     **
**   Taper 4 pour quitter       **
**********************************
```

### **Exemple de partie**
```
Entrez vos initiales (max 4 caracteres) : PAUL

**********************************
********* MODE FACILE ************
**********************************
**   Taper 1 pour Pierre        **
**   Taper 2 pour Papier        **
**   Taper 3 pour Ciseau         **

Action 1
Votre choix (1-3) : 1
Zoro choisit : Papier
Zoro gagne cette manche !
Score -> PAUL: 0 | Zoro: 1
```

---

## 🔧 Améliorations possibles

### **Court terme**
- [ ] Ajouter des couleurs dans le terminal (ANSI codes)
- [ ] Implémenter un système de sons/effets
- [ ] Ajouter un historique des coups joués

### **Moyen terme**
- [ ] Mode 2 joueurs humains
- [ ] Différents niveaux d'IA (facile/difficile)
- [ ] Statistiques détaillées par joueur
- [ ] Interface graphique (SDL, SFML, Qt)

### **Long terme**
- [ ] Mode en ligne (multijoueur réseau)
- [ ] Tournois avec classement ELO
- [ ] IA avec apprentissage automatique

---

## 📝 Notes techniques

### **Gestion de la mémoire**
- Utilisation de pointeurs pour les objets `Joueur`
- Libération correcte dans le destructeur `~Jeu()`
- Pas de fuites mémoire (si utilisé correctement)

### **Validation des entrées**
- La méthode `lireEntierSecurise()` empêche :
  - Les entrées non-numériques
  - Les valeurs hors limites
  - Les caractères résiduels dans le buffer

### **Matrices de règles**
Les règles sont codées dans des matrices :
- `0` : Égalité
- `1` : La machine (ligne) gagne
- `-1` : Le joueur (colonne) gagne

**Exemple (mode facile) :**
```cpp
int regles[3][3] = {
    {0, -1, 1},   // Pierre vs [Pierre, Papier, Ciseaux]
    {1, 0, -1},   // Papier vs [Pierre, Papier, Ciseaux]
    {-1, 1, 0}    // Ciseaux vs [Pierre, Papier, Ciseaux]
};
```

---

## 👨‍💻 Auteur

Projet développé dans le cadre d'un apprentissage des elements de programmation

---

## 📄 Licence

Ce projet est libre d'utilisation à des fins éducatives.

---

## 🆘 Support

En cas de problème :
1. Vérifiez que tous les fichiers sont présents
2. Compilez avec les warnings activés : `-Wall -Wextra`
3. Testez avec un débogueur si nécessaire : `gdb ./jajanken`

---

**Bon jeu ! 🎲**