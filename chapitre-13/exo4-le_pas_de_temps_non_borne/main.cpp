#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    long long v, B, D;
    cin >> v >> B >> D;

    long long t0;
    int N;
    cin >> t0 >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE" << endl;
        return 0;
    }

    long long distanceSans = 0;
    long long sautSans = 0;
    int imageSans = 0;

    long long distanceAvec = 0;
    long long sautAvec = 0;
    int imageAvec = 0;

    long long remplaces = 0;
    long long precedent = t0;

    for (int i = 1; i <= N; i++) {
        long long t, p;
        cin >> t >> p;

        long long pas = t - precedent;
        precedent = t;

        // sans borne : le pas est garde tel quel, meme negatif
        long long deplacementSans = v * pas * p;
        distanceSans = distanceSans + deplacementSans;

        long long absoluSans = deplacementSans;
        if (absoluSans < 0) {
            absoluSans = -absoluSans;
        }
        if (absoluSans > sautSans) {
            sautSans = absoluSans;
            imageSans = i;
        }

        // avec borne : un pas negatif ou plus grand que B est remplace
        long long pasBorne = pas;
        if (pas < 0 || pas > B) {
            pasBorne = D;
            remplaces++;
        }

        long long deplacementAvec = v * pasBorne * p;
        distanceAvec = distanceAvec + deplacementAvec;

        long long absoluAvec = deplacementAvec;
        if (absoluAvec < 0) {
            absoluAvec = -absoluAvec;
        }
        if (absoluAvec > sautAvec) {
            sautAvec = absoluAvec;
            imageAvec = i;
        }
    }

    cout << "SANS_BORNE DISTANCE " << distanceSans << " SAUT " << sautSans;
    if (sautSans == 0) {
        cout << " IMAGE AUCUNE" << endl;
    } else {
        cout << " IMAGE " << imageSans << endl;
    }

    cout << "AVEC_BORNE DISTANCE " << distanceAvec << " SAUT " << sautAvec;
    if (sautAvec == 0) {
        cout << " IMAGE AUCUNE" << endl;
    } else {
        cout << " IMAGE " << imageAvec << endl;
    }

    cout << "REMPLACES " << remplaces << endl;

    return 0;
}
