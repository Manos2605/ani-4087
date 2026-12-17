#include <iostream>
#include <cmath>

using namespace std;

int main(){
    long long A, T, K;
    cin >> A >> T >> K;

    // Le lacet et l'écart des deux simulations
    long long lacetM = 0, ecartM = A;
    long long lacetT = 0, ecartT = A;

    // Le premier essai ou chaque compteur est lu. -1 veut dire jamais.
    long long premierM = -1, premierT = -1;

    for(long long t=0; t<=K; t++){
        if(t > 0){
            // Le pas vaut l'écart divisé par 2, tronqué vers zéro
            long long pasM = ecartM / 2;
            // Si le pas vaut 0 et que l'écart n'est pas nul, le pas vaut 1 ou -1
            if(pasM == 0 && ecartM != 0){
                pasM = (ecartM > 0) ? 1 : -1;
            }
            lacetM = lacetM + pasM;
            ecartM = A - lacetM;

            long long pasT = ecartT / 2;
            if(pasT == 0 && ecartT != 0){
                pasT = (ecartT > 0) ? 1 : -1;
            }
            lacetT = lacetT + pasT;
            // Ancré à la tête, l'écart ne change pas
            ecartT = A;
        }

        // La lecture se teste dès l'essai 0
        if(premierM < 0 && llabs(ecartM) <= T){
            premierM = t;
        }
        if(premierT < 0 && llabs(ecartT) <= T){
            premierT = t;
        }

        cout << t << " " << lacetM << " " << ecartM << " " << lacetT << " " << ecartT << endl;
    }

    if(premierM < 0){
        cout << "MONDE JAMAIS" << endl;
    } else {
        cout << "MONDE LU " << premierM << endl;
    }

    if(premierT < 0){
        cout << "TETE JAMAIS" << endl;
    } else {
        cout << "TETE LU " << premierT << endl;
    }

    return 0;
}