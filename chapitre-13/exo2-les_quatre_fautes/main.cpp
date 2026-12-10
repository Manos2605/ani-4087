#include <iostream>
#include <cmath>
#include <string>

using namespace std;

int main() {
    const double PI = 3.14159265358979323846;

    long long v;
    int N;
    cin >> v >> N;

    if (N == 0) {
        cout << "AUCUNE POSE" << endl;
        return 0;
    }

    int comptePlonge = 0;
    int compteMonte = 0;
    int compteLent = 0;
    int compteRoule = 0;
    int compteGarde = 0;

    for (int i = 1; i <= N; i++) {
        long long lacet, tangage, roulis;
        cin >> lacet >> tangage >> roulis;

        double lacetRad = lacet * PI / 180.0;
        double tangageRad = tangage * PI / 180.0;
        double roulisRad = roulis * PI / 180.0;

        double fx = -cos(tangageRad) * sin(lacetRad);
        double fy = sin(tangageRad);
        double fz = -cos(tangageRad) * cos(lacetRad);

        // composante verticale de la droite de la tete
        double ry = sin(roulisRad) * cos(tangageRad);

        long long vy = llround(v * fy);
        long long h = llround(v * sqrt(fx * fx + fz * fz));
        long long ly = llround(v * ry);

        double avantAuSol = sqrt(fx * fx + fz * fz);

        bool plonge = (vy < 0);
        bool monte = (vy > 0);
        bool lent = (h < v);
        bool roule = (ly != 0);
        // le garde-fou se teste avant tout arrondi
        bool garde = (avantAuSol <= 0.0001);

        if (plonge) {
            comptePlonge++;
        }
        if (monte) {
            compteMonte++;
        }
        if (lent) {
            compteLent++;
        }
        if (roule) {
            compteRoule++;
        }
        if (garde) {
            compteGarde++;
        }

        cout << i << " " << vy << " " << h << " " << ly;

        if (plonge) {
            cout << " PLONGE";
        }
        if (monte) {
            cout << " MONTE";
        }
        if (lent) {
            cout << " LENT";
        }
        if (roule) {
            cout << " ROULE";
        }
        if (garde) {
            cout << " GARDE";
        }
        if (!plonge && !monte && !lent && !roule && !garde) {
            cout << " AUCUNE";
        }

        cout << endl;
    }

    cout << "PLONGE " << comptePlonge
         << " MONTE " << compteMonte
         << " LENT " << compteLent
         << " ROULE " << compteRoule
         << " GARDE " << compteGarde << endl;

    return 0;
}
