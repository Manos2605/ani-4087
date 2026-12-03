#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;

    if (N == 0) {
        cout << "AUCUNE CONFIGURATION" << endl;
        return 0;
    }

    vector<string> nom(N);
    vector<long long> debit(N);

    for (int i = 0; i < N; i++) {
        long long w, h, y, f;
        cin >> nom[i] >> w >> h >> y >> f;
        debit[i] = w * h * y * f;
    }

    for (int i = 0; i < N; i++) {
        cout << nom[i] << " DEBIT " << debit[i] << endl;
    }

    for (int i = 0; i < N; i++) {
        cout << "RAPPORT " << nom[i] << " " << debit[i] * 100 / debit[0] << endl;
    }

    int gourmand = 0;
    for (int i = 1; i < N; i++) {
        if (debit[i] > debit[gourmand]) {
            gourmand = i;
        }
    }

    cout << "PLUS_GOURMAND " << nom[gourmand] << endl;

    return 0;
}
