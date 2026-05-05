#include <iostream>
#include "jeu.h"
#include "menu.h"

using namespace std;

int main()
{
    cout << "Bienvenue au jeu du pendu !" << endl;

    bool continuer = true;

    while (continuer) {
        afficherMenu();

        auto choix = demanderChoixMenu();

        switch (choix) {
        case ChoixMenu::JOUER:
            jouerUnePartie();
            break;

        case ChoixMenu::QUITTER:
            cout << "Au revoir !" << endl;
            continuer = false;
            break;
        case ChoixMenu::INCORRECT:
        default:
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
