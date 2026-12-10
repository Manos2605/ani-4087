#include <iostream>

using namespace std;

int main() {
    long long vmax, F, Pf, Po, hz;
    int N;
    cin >> vmax >> F >> Pf >> Po >> hz >> N;

    long long fermeture = 0;
    long long maximum = 0;
    int imagesAssombries = 0;

    for (int i = 1; i <= N; i++) {
        long long vitesse;
        cin >> vitesse;

        if (vitesse > vmax) {
            vitesse = vmax;
        }

        long long cible = F * vitesse / vmax;

        if (cible > fermeture) {
            fermeture = fermeture + Pf;
            if (fermeture > cible) {
                fermeture = cible;
            }
        } else if (cible < fermeture) {
            fermeture = fermeture - Po;
            if (fermeture < cible) {
                fermeture = cible;
            }
        }

        if (fermeture > maximum) {
            maximum = fermeture;
        }
        if (fermeture > 0) {
            imagesAssombries++;
        }

        cout << i << " " << cible << " " << fermeture << endl;
    }

    // nombre d'images pour aller de 0 a F, arrondi a l'entier superieur
    long long imagesFermeture = (F + Pf - 1) / Pf;
    long long dureeFermeture = imagesFermeture * 1000 / hz;

    long long imagesOuverture = (F + Po - 1) / Po;
    long long dureeOuverture = imagesOuverture * 1000 / hz;

    cout << "FERMETURE " << imagesFermeture << " IMAGES " << dureeFermeture << " MS" << endl;
    cout << "OUVERTURE " << imagesOuverture << " IMAGES " << dureeOuverture << " MS" << endl;
    cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << imagesAssombries << endl;

    return 0;
}
