#include "jeu.h"

#include <iostream>
#include <string>
#include <random>
#include <chrono>
#include "asciiart.h"
#include "motsPossibles.h"

using namespace std;

void jouerUnePartie() {
    string mot = generateMot();
    string progres = string(mot.length(), '-');
    int echecs = 0;

    while (progres != mot) {
        char proposition = proposezUneLettre();
        bool correcte = false;
        for (char &lettre : mot) {
            if (lettre == proposition) {
                correcte = true;
                // https://stackoverflow.com/a/15149646/18396947
                progres[&lettre - &mot[0]] = lettre;
            }
        }
        if (!correcte) {
            afficherPendu(echecs++);
            if (nombredEtapes <= echecs) {
                cout << "Vous avez perdu." << endl;
                break;
            }
        }
        afficherProgres(progres);
    }
    if (progres == mot) {
        cout << "Vous avez gagné !" << endl;
    }
}

char proposezUneLettre() {
    cout << "Proposez une lettre : ";
    char proposition{};
    cin >> proposition;
    return proposition;
}

void afficherProgres(string& progres) {
    for (char lettre : progres) {
        cout << lettre << " ";
    }
    cout << endl;
}

const char * generateMot() {
    time_t now = chrono::system_clock::to_time_t(chrono::system_clock::now());
    mt19937 rng(now);
    uniform_int_distribution<int> dist(0, TAILLE_MOTS_POSSIBLES);
    auto randomIndex = dist(rng);
    return motsPossibles[randomIndex];
}
