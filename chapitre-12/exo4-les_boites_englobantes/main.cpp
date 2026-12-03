#include <iostream>
#include <vector>

using namespace std;

long long tournerX(long long x, long long z, int k) {
    if (k == 0) return x;
    if (k == 1) return z;
    if (k == 2) return -x;
    return -z;
}

long long tournerZ(long long x, long long z, int k) {
    if (k == 0) return z;
    if (k == 1) return -x;
    if (k == 2) return -z;
    return x;
}

bool elimine(long long px, long long pz, long long phx, long long phz,
             long long cx, long long cz, int k, long long F) {
    long long xs[4];
    long long zs[4];
    xs[0] = px - phx; zs[0] = pz - phz;
    xs[1] = px + phx; zs[1] = pz - phz;
    xs[2] = px - phx; zs[2] = pz + phz;
    xs[3] = px + phx; zs[3] = pz + phz;

    bool droit = true;
    bool gauche = true;
    bool fond = true;

    for (int i = 0; i < 4; i++) {
        long long x = xs[i] - cx;
        long long z = zs[i] - cz;
        long long X = tournerX(x, z, k);
        long long Z = tournerZ(x, z, k);

        if (!(X + Z > 0)) droit = false;
        if (!(Z - X > 0)) gauche = false;
        if (!(Z < -F)) fond = false;
    }

    // il faut que les quatre coins soient dehors du meme bord
    return droit || gauche || fond;
}

int main() {
    long long F;
    int V;
    cin >> F >> V;

    vector<long long> cx(V), cz(V);
    vector<int> k(V);
    for (int i = 0; i < V; i++) {
        cin >> cx[i] >> cz[i] >> k[i];
    }

    int N;
    cin >> N;

    vector<long long> x(N), z(N), hx(N), hz(N);
    for (int i = 0; i < N; i++) {
        cin >> x[i] >> z[i] >> hx[i] >> hz[i];
    }

    if (V == 0) {
        cout << "AUCUNE VUE" << endl;
        return 0;
    }

    for (int j = 0; j < V; j++) {
        int eliminesJuste = 0;
        int dessinesJuste = 0;
        int eliminesOubli = 0;
        int dessinesOubli = 0;

        for (int i = 0; i < N; i++) {
            // boite juste : dans l'espace du monde
            if (elimine(x[i], z[i], hx[i], hz[i], cx[j], cz[j], k[j], F)) {
                eliminesJuste++;
            } else {
                dessinesJuste++;
            }

            // boite oubliee : restee a l'origine
            if (elimine(0, 0, hx[i], hz[i], cx[j], cz[j], k[j], F)) {
                eliminesOubli++;
            } else {
                dessinesOubli++;
            }
        }

        cout << "VUE " << j + 1 << " JUSTE ELIMINES " << eliminesJuste
             << " DESSINES " << dessinesJuste << endl;
        cout << "VUE " << j + 1 << " OUBLI ELIMINES " << eliminesOubli
             << " DESSINES " << dessinesOubli << endl;
    }

    return 0;
}
