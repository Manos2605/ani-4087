#include <iostream>
#include <string>

using namespace std;

int main() {
    long long L;
    cin >> L;

    long long px, pz;
    cin >> px >> pz;

    int N;
    cin >> N;

    bool tenue = false;
    bool viseeValide = false;
    long long viseX = 0;
    long long viseZ = 0;

    long long sauts = 0;

    for (int i = 1; i <= N; i++) {
        int g;
        long long ox, oy, oz, dx, dy, dz;
        cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            if (dy >= 0) {
                // le rayon ne descend pas : il ne touche pas le sol
                viseeValide = false;
                cout << i << " VISE HORS" << endl;
            } else {
                // division entiere, tronquee vers zero
                long long x = ox + dx * oy / (-dy);
                long long z = oz + dz * oy / (-dy);

                if (x >= -L && x <= L && z >= -L && z <= L) {
                    viseeValide = true;
                    viseX = x;
                    viseZ = z;
                    cout << i << " VISE " << x << " " << z << endl;
                } else {
                    viseeValide = false;
                    cout << i << " VISE HORS" << endl;
                }
            }
            tenue = true;
        } else {
            if (tenue) {
                // relachement : seul compte ce qu'on visait a la derniere image tenue
                if (viseeValide) {
                    px = viseX;
                    pz = viseZ;
                    sauts++;
                    cout << i << " SAUT " << px << " " << pz << endl;
                } else {
                    cout << i << " ANNULE" << endl;
                }
            }
            tenue = false;
        }
    }

    cout << "POSITION " << px << " " << pz << endl;
    cout << "SAUTS " << sauts << endl;

    return 0;
}
