#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool estEntier(const string &s) {
    if (s.empty()) {
        return false;
    }
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;

    string deplacement = "teleportation";
    string rotation = "crans";
    string angle = "30";
    string vignettage = "modere";
    string vitesse = "2500";

    bool deplacementChoisi = false;
    bool rotationChoisi = false;
    bool angleChoisi = false;
    bool vignettageChoisi = false;
    bool vitesseChoisie = false;

    vector<string> refuses;
    vector<string> inconnues;

    for (int i = 0; i < N; i++) {
        string cle, valeur;
        cin >> cle >> valeur;

        if (cle == "deplacement") {
            if (valeur == "teleportation" || valeur == "continu") {
                deplacement = valeur;
                deplacementChoisi = true;
            } else {
                refuses.push_back(cle);
            }
        } else if (cle == "rotation") {
            if (valeur == "crans" || valeur == "continue") {
                rotation = valeur;
                rotationChoisi = true;
            } else {
                refuses.push_back(cle);
            }
        } else if (cle == "angle") {
            bool bon = estEntier(valeur) && valeur.size() <= 9;
            if (bon) {
                long long a = stoll(valeur);
                if (a >= 15 && a <= 90) {
                    angle = valeur;
                    angleChoisi = true;
                } else {
                    refuses.push_back(cle);
                }
            } else {
                refuses.push_back(cle);
            }
        } else if (cle == "vignettage") {
            if (valeur == "aucun" || valeur == "leger" ||
                valeur == "modere" || valeur == "fort") {
                vignettage = valeur;
                vignettageChoisi = true;
            } else {
                refuses.push_back(cle);
            }
        } else if (cle == "vitesse") {
            bool bon = estEntier(valeur) && valeur.size() <= 9;
            if (bon) {
                long long v = stoll(valeur);
                if (v >= 1000 && v <= 3000) {
                    vitesse = valeur;
                    vitesseChoisie = true;
                } else {
                    refuses.push_back(cle);
                }
            } else {
                refuses.push_back(cle);
            }
        } else {
            inconnues.push_back(cle);
        }
    }

    cout << "deplacement " << deplacement << " "
         << (deplacementChoisi ? "CHOISI" : "DEFAUT") << endl;
    cout << "rotation " << rotation << " "
         << (rotationChoisi ? "CHOISI" : "DEFAUT") << endl;
    cout << "angle " << angle << " "
         << (angleChoisi ? "CHOISI" : "DEFAUT") << endl;
    cout << "vignettage " << vignettage << " "
         << (vignettageChoisi ? "CHOISI" : "DEFAUT") << endl;
    cout << "vitesse " << vitesse << " "
         << (vitesseChoisie ? "CHOISI" : "DEFAUT") << endl;

    cout << "acceleration aucune FIXE" << endl;
    cout << "vertical jamais FIXE" << endl;

    cout << "REFUSES";
    if (refuses.empty()) {
        cout << " AUCUN";
    } else {
        for (int i = 0; i < (int)refuses.size(); i++) {
            cout << " " << refuses[i];
        }
    }
    cout << endl;

    cout << "INCONNUES";
    if (inconnues.empty()) {
        cout << " AUCUNE";
    } else {
        for (int i = 0; i < (int)inconnues.size(); i++) {
            cout << " " << inconnues[i];
        }
    }
    cout << endl;

    return 0;
}
