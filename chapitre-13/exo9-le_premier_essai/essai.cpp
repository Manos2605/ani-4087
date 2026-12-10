#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Mouvement {
    long long instant;
    string genre;
};

struct Segment {
    long long debut;
    long long fin;
    string genre;
    string risque;
};

string risqueDe(const string &genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return "NUL";
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    return "TRES_FORT"; // ROTATION et SUBI
}

int main() {
    long long T;
    int N;
    cin >> T >> N;

    vector<Mouvement> mouvements;
    vector<long long> signes;

    for (int i = 0; i < N; i++) {
        long long t;
        string type, genre;
        cin >> t >> type >> genre;

        if (type == "MOUVEMENT") {
            Mouvement m;
            m.instant = t;
            m.genre = genre;
            mouvements.push_back(m);
        } else {
            signes.push_back(t);
        }
    }

    vector<Segment> segments;

    for (int i = 0; i < (int)mouvements.size(); i++) {
        Segment s;
        s.debut = mouvements[i].instant;
        if (i + 1 < (int)mouvements.size()) {
            s.fin = mouvements[i + 1].instant;
        } else {
            s.fin = T;
        }
        s.genre = mouvements[i].genre;
        s.risque = risqueDe(s.genre);
        segments.push_back(s);
    }

    if (segments.empty()) {
        cout << "SEGMENT AUCUN" << endl;
    } else {
        for (int i = 0; i < (int)segments.size(); i++) {
            cout << "SEGMENT " << segments[i].debut << " " << segments[i].fin
                 << " " << segments[i].genre << " " << segments[i].risque << endl;
        }
    }

    bool signeTrouve = false;
    long long premiereSigne = 0;
    string genrePremierSigne = "";

    for (int i = 0; i < (int)signes.size(); i++) {
        for (int j = 0; j < (int)segments.size(); j++) {
            if (signes[i] >= segments[j].debut && signes[i] < segments[j].fin) {
                signeTrouve = true;
                premiereSigne = signes[i];
                genrePremierSigne = segments[j].genre;
                break;
            }
        }
        if (signeTrouve) {
            break;
        }
    }

    long long arret;
    if (signeTrouve) {
        cout << "PREMIER_SIGNE " << premiereSigne << " " << genrePremierSigne << endl;
        arret = premiereSigne;
    } else {
        cout << "PREMIER_SIGNE AUCUN" << endl;
        arret = T;
    }

    cout << "ARRET " << arret << endl;

    long long conflit = 0;
    for (int i = 0; i < (int)segments.size(); i++) {
        if (segments[i].risque == "FORT" || segments[i].risque == "TRES_FORT") {
            long long debut = segments[i].debut;
            long long fin = segments[i].fin;
            if (fin > arret) {
                fin = arret;
            }
            if (fin > debut) {
                conflit = conflit + (fin - debut);
            }
        }
    }

    cout << "CONFLIT " << conflit << endl;
    cout << "DE_TROP " << T - arret << endl;

    return 0;
}
