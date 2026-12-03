#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    long long B;
    int R;
    cin >> B >> R;

    if (R == 0) {
        cout << "AUCUNE MESURE" << endl;
        return 0;
    }

    for (int s = 0; s < R; s++) {
        string nom;
        int n;
        cin >> nom >> n;

        vector<long long> g(n), c(n), i(n);

        for (int j = 0; j < n; j++) {
            cin >> g[j] >> c[j] >> i[j];
        }

        sort(g.begin(), g.end());
        sort(c.begin(), c.end());
        sort(i.begin(), i.end());

        long long mg = g[(n - 1) / 2];
        long long mc = c[(n - 1) / 2];
        long long mi = i[(n - 1) / 2];

        long long cadence = 1000000 / mi;

        // un temps est grand quand deux fois sa mediane depasse le budget
        bool carteGrande = (2 * mg > B);
        bool procGrand = (2 * mc > B);

        string verdict;

        if (carteGrande && procGrand) {
            verdict = "LES_DEUX";
        } else if (carteGrande) {
            verdict = "CARTE";
        } else if (procGrand) {
            verdict = "PROCESSEUR";
        } else if (mi > B) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        cout << nom << " GPU " << mg << " CPU " << mc
             << " INTERVALLE " << mi << " CADENCE " << cadence
             << " " << verdict << endl;
    }

    return 0;
}
