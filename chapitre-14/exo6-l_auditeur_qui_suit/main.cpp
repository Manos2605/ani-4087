#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

int main(){
    long long hx, hy, hz;
    long long sx, sy, sz;
    cin >> hx >> hy >> hz;
    cin >> sx >> sy >> sz;

    string mode;
    cin >> mode;

    int N;
    cin >> N;

    vector<long long> lacets(N);
    for(int i=0; i<N; i++){
        cin >> lacets[i];
    }

    const double PI = acos(-1.0);

    // Le vecteur de la tête à la source, en mètres
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = sqrt(vx * vx + vy * vy + vz * vz);

    // Les couples g d déjà sortis, sur les valeurs arrondies
    vector<long long> dejaVus;
    int differentes = 0;

    for(int i=0; i<N; i++){
        // Le lacet affiché est toujours celui lu
        long long lacetLu = lacets[i];
        // En mode FIGEE, l'auditeur garde le premier lacet de la liste
        long long lacetAuditeur = (mode == "FIGEE") ? lacets[0] : lacets[i];

        double L = lacetAuditeur * PI / 180.0;

        double g, d;

        if(dist == 0.0){
            // Même position : g = d = 1
            g = 1.0;
            d = 1.0;
        } else {
            // La droite de la tête vaut (cos L, 0, -sin L)
            double c = (vx * cos(L) - vz * sin(L)) / dist;
            // Le plancher d'un mètre protège l'oreille
            double att = (dist > 1.0) ? 1.0 / dist : 1.0;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        string cote;
        if(d > 1.3 * g){
            cote = "DROITE";
        } else if(g > 1.3 * d){
            cote = "GAUCHE";
        } else {
            cote = "INCERTAIN";
        }

        cout << lacetLu << " " << fixed << setprecision(3) << g << " " << d << " " << cote << endl;

        // Les couples comptés sur les valeurs arrondies
        long long gi = llround(g * 1000.0);
        long long di = llround(d * 1000.0);
        long long cle = gi * 10000 + di;

        bool nouveau = true;
        for(size_t j=0; j<dejaVus.size(); j++){
            if(dejaVus[j] == cle){
                nouveau = false;
            }
        }
        if(nouveau){
            dejaVus.push_back(cle);
            differentes++;
        }
    }

    cout << "DIFFERENTES " << differentes << endl;

    return 0;
}