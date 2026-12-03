#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;

    long long mono = 0;
    long long stereo = 0;
    vector<string> doubler;

    for (int i = 0; i < N; i++) {
        string nom;
        long long coutTache;
        char P;
        cin >> nom >> coutTache >> P;

        mono = mono + coutTache;

        if (P == 'V') {
            // depend du point de vue : une fois par oeil
            stereo = stereo + 2 * coutTache;
            doubler.push_back(nom);
        } else {
            // une seule fois par trame
            stereo = stereo + coutTache;
        }
    }

    long long naif = 2 * mono;
    long long economie = naif - stereo;

    cout << "MONO " << mono << endl;
    cout << "STEREO " << stereo << endl;

    if (mono == 0) {
        cout << "RAPPORT AUCUN" << endl;
    } else {
        cout << "RAPPORT " << stereo * 100 / mono << endl;
    }

    cout << "NAIF " << naif << endl;
    cout << "ECONOMIE " << economie << endl;

    cout << "DOUBLENT";
    if (doubler.empty()) {
        cout << " AUCUN";
    } else {
        for (int i = 0; i < (int)doubler.size(); i++) {
            cout << " " << doubler[i];
        }
    }
    cout << endl;

    return 0;
}
