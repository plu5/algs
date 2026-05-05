#include "asciiart.h"

#include <iostream>

using namespace std;

auto etapes = generateEtapes();
int nombredEtapes = etapes.size();

array<const char *, 6> generateEtapes() {
    array<const char *, 6> arr = {};
    arr[0] = R"(






                                                  _____)";
    arr[1] = R"(

                                                    |
                                                    |
                                                    |
                                                    |
                                                    |
                                                  __|__)";
    arr[2] = R"(
                                                    ______
                                                    |
                                                    |
                                                    |
                                                    |
                                                    |
                                                  __|__)";
    arr[3] = R"(
                                                    ______
                                                    |/
                                                    |
                                                    |
                                                    |
                                                    |
                                                  __|__)";
    arr[4] = R"(
                                                    ______
                                                    |/   |
                                                    |
                                                    |
                                                    |
                                                    |
                                                  __|__)";
    arr[5] = R"(
                                                    ______
                                                    |/   |
                                                    |    o
                                                    |   /|\
                                                    |   / \
                                                    |
                                                  __|__)";

    return arr;
}

void afficherPendu(int etape) {
    cout << etapes[etape] << endl;
}
