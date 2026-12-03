#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Groupe {
    string maillage;
    string materiau;
    int nombre;
};

int main() {
    long long E, M, c;
    cin >> E >> M >> c;

    int N;
    cin >> N;

    vector<Groupe> groupes;

    for (int i = 0; i < N; i++) {
        string maillage, materiau;
        cin >> maillage >> materiau;

        bool trouve = false;
        for (int j = 0; j < (int)groupes.size(); j++) {
            if (groupes[j].maillage == maillage && groupes[j].materiau == materiau) {
                groupes[j].nombre++;
                trouve = true;
                break;
            }
        }

        if (!trouve) {
            Groupe g;
            g.maillage = maillage;
            g.materiau = materiau;
            g.nombre = 1;
            groupes.push_back(g);
        }
    }

    if (N == 0) {
        cout << "AUCUN GROUPE" << endl;
    }

    long long sommeK = 0;

    for (int j = 0; j < (int)groupes.size(); j++) {
        // paquets d'au plus M instances, arrondi au-dessus
        long long k = (groupes[j].nombre + M - 1) / M;
        sommeK = sommeK + k;

        cout << "GROUPE " << groupes[j].maillage << " " << groupes[j].materiau
             << " " << groupes[j].nombre << " ORDRES " << k << endl;
    }

    long long o1 = E * N;
    long long o2 = E * sommeK;
    long long x1 = o1 * c;
    long long x2 = o2 * c;
    long long gain = x1 - x2;

    cout << "UN_PAR_UN " << o1 << " CPU " << x1 << endl;
    cout << "INSTANCIE " << o2 << " CPU " << x2 << endl;
    cout << "GAIN " << gain << endl;

    return 0;
}
