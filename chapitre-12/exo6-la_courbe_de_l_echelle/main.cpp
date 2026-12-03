#include <iostream>
#include <string>

using namespace std;

int main() {
    string type;
    cin >> type;

    long long W, H;
    if (type == "CASQUE") {
        cin >> W >> H;
    } else {
        long long L, HH;
        cin >> L >> HH;
        W = L / 2;  // une moitie de fenetre par oeil
        H = HH;
    }

    long long a, b, T;
    cin >> a >> b >> T;

    int N;
    cin >> N;

    cout << "RECOMMANDE " << W << " " << H << endl;

    long long meilleure = -1;

    for (int i = 0; i < N; i++) {
        long long s;
        cin >> s;

        // on borne l'echelle entre 20 et 200
        if (s < 20) s = 20;
        if (s > 200) s = 200;

        long long w = W * s / 100;
        long long h = H * s / 100;

        // aucun cote ne descend sous 64
        if (w < 64) w = 64;
        if (h < 64) h = 64;

        long long p = w * h;

        // division tronquee a la fin
        long long gpu = a + b * p / 1000000;

        bool ok = (gpu <= T);

        cout << s << " " << w << " " << h << " " << p << " " << gpu << " ";
        if (ok) {
            cout << "OK" << endl;
        } else {
            cout << "TROP" << endl;
        }

        if (ok && s > meilleure) {
            meilleure = s;
        }
    }

    if (meilleure == -1) {
        cout << "MEILLEURE AUCUNE" << endl;
    } else {
        cout << "MEILLEURE " << meilleure << endl;
    }

    return 0;
}
