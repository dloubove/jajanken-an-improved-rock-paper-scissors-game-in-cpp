#include <string>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <tuple>
#include <cstdlib>
#include <ctime>
using namespace std;
#include "Joueur.h"
#include "Jeu.h"
int main() {
    srand((unsigned)time(nullptr));
    Jeu monJeu;
    monJeu.menuPrincipal();
    return 0;
}