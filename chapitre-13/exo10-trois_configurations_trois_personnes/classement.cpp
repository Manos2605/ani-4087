#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Personne {
    string nom;
    vector<string> configurations;
    vector<long long> notes;
};

int main() {
    int P, C;
    cin >> P >> C;

    if (P == 0) {
        cout << "AUCUNE PERSONNE" << endl;
        return 0;
    }

    vector<string> noms(C);
    for (int j = 0; j < C; j++) {
        cin >> noms[j];
    }

    vector<Personne> personnes(P);

    for (int i = 0; i < P; i++) {
        cin >> personnes[i].nom;
        personnes[i].configurations.resize(C);
        personnes[i].notes.resize(C);

        for (int j = 0; j < C; j++) {
            cin >> personnes[i].configurations[j] >> personnes[i].notes[j];
        }
    }

    // classement de chaque personne : note decroissante, puis ordre de la ligne des noms
    vector<vector<int> > classements(P);

    for (int i = 0; i < P; i++) {
        vector<long long> noteDeLaConfiguration(C, 0);
        for (int k = 0; k < C; k++) {
            for (int j = 0; j < C; j++) {
                if (noms[j] == personnes[i].configurations[k]) {
                    noteDeLaConfiguration[j] = personnes[i].notes[k];
                }
            }
        }

        vector<int> ordre(C);
        for (int j = 0; j < C; j++) {
            ordre[j] = j;
        }

        // tri par insertion : la meilleure note d'abord, a note egale l'ordre des noms
        for (int a = 1; a < C; a++) {
            int courant = ordre[a];
            int b = a - 1;
            while (b >= 0 && noteDeLaConfiguration[ordre[b]] < noteDeLaConfiguration[courant]) {
                ordre[b + 1] = ordre[b];
                b--;
            }
            ordre[b + 1] = courant;
        }

        classements[i] = ordre;

        cout << personnes[i].nom;
        for (int j = 0; j < C; j++) {
            cout << " " << noms[ordre[j]];
        }
        cout << endl;
    }

    bool identiques = true;
    for (int i = 1; i < P; i++) {
        for (int j = 0; j < C; j++) {
            if (classements[i][j] != classements[0][j]) {
                identiques = false;
            }
        }
    }

    if (identiques) {
        cout << "IDENTIQUES OUI" << endl;
    } else {
        cout << "IDENTIQUES NON" << endl;
    }

    // moyenne par configuration, en dixiemes
    for (int j = 0; j < C; j++) {
        long long somme = 0;
        for (int i = 0; i < P; i++) {
            for (int k = 0; k < C; k++) {
                if (personnes[i].configurations[k] == noms[j]) {
                    somme = somme + personnes[i].notes[k];
                }
            }
        }
        cout << "MOYENNE " << noms[j] << " " << somme * 10 / P << endl;
    }

    // moyenne des notes donnees a chaque rang de passage
    for (int rang = 1; rang <= C; rang++) {
        long long somme = 0;
        for (int i = 0; i < P; i++) {
            int indice = classements[i][rang - 1];
            for (int k = 0; k < C; k++) {
                if (personnes[i].configurations[k] == noms[indice]) {
                    somme = somme + personnes[i].notes[k];
                }
            }
        }
        cout << "PASSAGE " << rang << " " << somme * 10 / P << endl;
    }

    // premiere partout
    int premierPartout = -1;
    for (int j = 0; j < C; j++) {
        bool partout = true;
        for (int i = 0; i < P; i++) {
            if (classements[i][0] != j) {
                partout = false;
            }
        }
        if (partout) {
            premierPartout = j;
            break;
        }
    }

    if (premierPartout == -1) {
        cout << "PREMIER_PARTOUT AUCUNE" << endl;
    } else {
        cout << "PREMIER_PARTOUT " << noms[premierPartout] << endl;
    }

    // seconde partout
    int secondPartout = -1;
    if (C >= 2) {
        for (int j = 0; j < C; j++) {
            bool partout = true;
            for (int i = 0; i < P; i++) {
                if (classements[i][1] != j) {
                    partout = false;
                }
            }
            if (partout) {
                secondPartout = j;
                break;
            }
        }
    }

    if (secondPartout == -1) {
        cout << "SECOND_PARTOUT AUCUNE" << endl;
    } else {
        cout << "SECOND_PARTOUT " << noms[secondPartout] << endl;
    }

    return 0;
}
