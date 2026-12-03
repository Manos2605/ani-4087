#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Poste {
    string nom;
    long long cout;
};

int main() {
    long long tout;
    int N;
    cin >> tout >> N;

    vector<Poste> postes(N);

    for (int i = 0; i < N; i++) {
        long long t;
        cin >> postes[i].nom >> t;
        postes[i].cout = tout - t;
    }

    // tri du plus cher au moins cher (a cout egal, l'ordre d'entree reste)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (postes[j].cout < postes[j + 1].cout) {
                Poste temp = postes[j];
                postes[j] = postes[j + 1];
                postes[j + 1] = temp;
            }
        }
    }

    long long total = 0;

    for (int i = 0; i < N; i++) {
        cout << i + 1 << " " << postes[i].nom << " " << postes[i].cout << endl;
        total = total + postes[i].cout;
    }

    cout << "TOTAL " << total << endl;
    cout << "RESTE " << tout - total << endl;

    return 0;
}
