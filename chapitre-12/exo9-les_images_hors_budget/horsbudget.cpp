#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long B, L;
    int N;
    cin >> B >> L >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE" << endl;
        return 0;
    }

    vector<long long> temps(N);
    long long somme = 0;

    for (int i = 0; i < N; i++) {
        cin >> temps[i];
        somme = somme + temps[i];
    }

    cout << "MOYENNE " << somme / N << endl;

    vector<long long> tri = temps;
    sort(tri.begin(), tri.end());

    cout << "MEDIANE " << tri[(N - 1) / 2] << endl;
    cout << "MAX " << tri[N - 1] << endl;

    int hors = 0;
    for (int i = 0; i < N; i++) {
        if (temps[i] > B) {
            hors++;
        }
    }

    cout << "HORS_BUDGET " << hors << endl;
    cout << "POUR_MILLE " << (long long)hors * 1000 / N << endl;

    // histogramme : premiere classe au multiple de L inferieur ou egal au min
    long long debut = (tri[0] / L) * L;
    long long fin = (tri[N - 1] / L) * L;

    for (long long a = debut; a <= fin; a = a + L) {
        int compte = 0;
        for (int i = 0; i < N; i++) {
            if (temps[i] >= a && temps[i] < a + L) {
                compte++;
            }
        }
        cout << "HISTO " << a << " " << compte << endl;
    }

    // plus longue suite d'images hors budget
    int meilleure = 0;
    int meilleurDebut = 0;
    int longueur = 0;
    int debutSuite = 0;

    for (int i = 0; i < N; i++) {
        if (temps[i] > B) {
            if (longueur == 0) {
                debutSuite = i + 1;
            }
            longueur++;
            if (longueur > meilleure) {
                meilleure = longueur;
                meilleurDebut = debutSuite;
            }
        } else {
            longueur = 0;
        }
    }

    if (meilleure == 0) {
        cout << "SERIE 0" << endl;
    } else {
        cout << "SERIE " << meilleure << " DEBUT " << meilleurDebut << endl;
    }

    return 0;
}
