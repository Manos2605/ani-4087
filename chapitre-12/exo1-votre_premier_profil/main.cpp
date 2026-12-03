#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;

    if (N == 0) {
        cout << "AUCUNE MESURE" << endl;
        return 0;
    }

    vector<long long> g(N), c(N), o(N), e(N), l(N);
    for (int i = 0; i < N; i++) {
        cin >> g[i] >> c[i] >> o[i] >> e[i] >> l[i];
    }

    // chaque compteur se trie tout seul
    sort(g.begin(), g.end());
    sort(c.begin(), c.end());
    sort(o.begin(), o.end());
    sort(e.begin(), e.end());
    sort(l.begin(), l.end());

    int milieu = (N - 1) / 2;

    cout << "GPU MEDIANE " << g[milieu] << " MAX " << g[N - 1] << endl;
    cout << "CPU MEDIANE " << c[milieu] << " MAX " << c[N - 1] << endl;
    cout << "ORDRES MEDIANE " << o[milieu] << " MAX " << o[N - 1] << endl;
    cout << "ELIMINES MEDIANE " << e[milieu] << " MAX " << e[N - 1] << endl;
    cout << "LOTS MEDIANE " << l[milieu] << " MAX " << l[N - 1] << endl;

    // on compare les medianes, pas les maximums
    if (g[milieu] > c[milieu]) {
        cout << "LIMITE CARTE" << endl;
    } else if (c[milieu] > g[milieu]) {
        cout << "LIMITE PROCESSEUR" << endl;
    } else {
        cout << "LIMITE EGALITE" << endl;
    }

    return 0;
}
