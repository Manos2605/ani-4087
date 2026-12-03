#include <iostream>
#include <string>

using namespace std;

int main() {
    long long v, dt, T;
    cin >> v >> dt >> T;

    long long attendue = T * v * dt;
    cout << "ATTENDUE " << attendue << endl;

    int N;
    cin >> N;

    int fausses = 0;

    for (int i = 1; i <= N; i++) {
        int E;
        string D;
        long long K;
        cin >> E >> D >> K;

        long long u;
        if (D == "DEHORS") {
            u = 1;
        } else {
            u = E;  // une mise a jour par oeil
        }

        // division tronquee vers zero, comme en C++
        long long position = T * u * v * dt / K;

        string verdict;
        if (u == K) {
            verdict = "JUSTE";
        } else if (u > K) {
            verdict = "TROP_VITE";
        } else {
            verdict = "TROP_LENT";
        }

        if (verdict != "JUSTE") {
            fausses++;
        }

        cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << endl;
    }

    cout << "FAUSSES " << fausses << endl;

    return 0;
}
