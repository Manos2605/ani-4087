#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

int main(){
    int K;
    cin >> K;

    string modele[8];
    double minim[8], maxim[8], chute[8];

    for(int i=0; i<K; i++){
        int r;
        cin >> modele[i] >> minim[i] >> maxim[i] >> r;
        // La chute divisée par 100, sans division entière
        chute[i] = r / 100.0;
    }

    int N;
    cin >> N;

    vector<long long> dist(N);
    for(int j=0; j<N; j++){
        cin >> dist[j];
    }

    for(int i=0; i<K; i++){
        // Le plus petit et le plus grand des gains arrondis, en millièmes
        long long minM = 1001;
        long long maxM = -1;

        for(int j=0; j<N; j++){
            double d = static_cast<double>(dist[j]);
            double g;

            if(modele[i] == "INVERSE"){
                if(d < minim[i]){
                    g = 1.0;
                } else if(d > maxim[i]){
                    g = 0.0;
                } else {
                    g = minim[i] / (minim[i] + chute[i] * (d - minim[i]));
                }
            } else if(modele[i] == "LINEAIRE"){
                g = 1.0 - chute[i] * (d - minim[i]) / (maxim[i] - minim[i]);
                // Ramené entre 0 et 1
                if(g < 0.0){ g = 0.0; }
                if(g > 1.0){ g = 1.0; }
            } else if(modele[i] == "EXPONENTIEL"){
                if(d < minim[i]){
                    g = 1.0;
                } else {
                    g = pow(d / minim[i], -chute[i]);
                    // Ramené entre 0 et 1
                    if(g < 0.0){ g = 0.0; }
                    if(g > 1.0){ g = 1.0; }
                }
            } else {
                // AUCUN : le gain vaut toujours 1
                g = 1.0;
            }

            // Arrondi au millième le plus proche
            long long gM = llround(g * 1000.0);

            cout << (i + 1) << " " << dist[j] << " "
                 << fixed << setprecision(3) << gM / 1000.0 << endl;

            if(gM < minM){ minM = gM; }
            if(gM > maxM){ maxM = gM; }
        }

        if(N == 0){
            cout << (i + 1) << " ECART " << fixed << setprecision(3) << 0.000 << endl;
        } else {
            // L'écart entre le plus grand et le plus petit des gains arrondis
            cout << (i + 1) << " ECART " << fixed << setprecision(3)
                 << (maxM - minM) / 1000.0 << endl;
        }
    }

    return 0;
}