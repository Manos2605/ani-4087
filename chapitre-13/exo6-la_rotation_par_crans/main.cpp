#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    long long S, C;
    cin >> S >> C;

    int N;
    cin >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE" << endl;
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    int crans = 0;
    int sansArmement = 0;

    for (int i = 1; i <= N; i++) {
        long long a;
        cin >> a;

        long long absolu = a;
        if (absolu < 0) {
            absolu = -absolu;
        }

        long long pivot = 0;

        if (!arme && absolu > S) {
            // franchissement du seuil : un seul cran
            if (a > 0) {
                pivot = C;
            } else {
                pivot = -C;
            }
            arme = true;
        } else if (arme && 2 * absolu < S) {
            // il faut relacher sous la moitie du seuil pour rearmer
            arme = false;
        }

        cumul = cumul + pivot;

        if (pivot != 0) {
            crans++;
        }
        if (absolu > S) {
            sansArmement++;
        }

        long long lacet = ((cumul % 360) + 360) % 360;

        cout << i << " " << pivot << " " << lacet << endl;
    }

    cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << endl;

    return 0;
}
