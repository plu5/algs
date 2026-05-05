#ifndef MENU_H
#define MENU_H

enum class ChoixMenu {
    JOUER = 'j',
    QUITTER = 'q',
    INCORRECT
};

ChoixMenu demanderChoixMenu();
void afficherMenu();

#endif // MENU_H
