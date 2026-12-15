#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    double L, C;
    long long px, pz, nx, nz, h;
    int N, k=0;
    double max_d = -1.0;

    cin >> L >> C;
    cin >> px >> pz >> nx >> nz >> h;
    cin >> N;

    const double PI = acos(-1.0);

    // La densité
    double D = L / C;
    // L'angle minimal pour 20 pixels
    double A = 20.0 / D;

    for(int i=1; i<=N; i++){
        long long x, z;

        cin >> x >> z;

        long long vx = x - px;
        long long vz = z - pz;

        long long dot = vx * nx + vz * nz;
        long long dist2 = vx * vx + vz * vz;

        if (dot <= 0) {
            cout << i << " DOS" << endl;
        } else if(dist2 < 250000){
            long long d_aff = static_cast<long long>(round(sqrt(static_cast<double>(dist2))));
            cout << i << " " << d_aff << " TROP_PRES" << endl;
        } else{
            double d = sqrt(static_cast<double>(dist2));
            if(d > max_d){
                max_d = d;
            }

            // Calcule l'angle couvert a en degrés
            double a = 2.0 * atan(h / (2.0 * d)) * 180.0 / PI;

            // Calcule le nombre de pixels couverts
            double p = a * D;

            long long d_aff = static_cast<long long>(round(d));

            if(p < 12){
                cout << i << " " << d_aff << " " << fixed << setprecision(1) << p << " " << "ILLISIBLE" << endl;
            } else if(p < 20){
                cout << i << " " << d_aff << " " << fixed << setprecision(1) << p << " " << "PENIBLE" << endl;
            } else{
                cout << i << " " << d_aff << " " << fixed << setprecision(1) << p << " " << "LISIBLE" << endl;
                k++;
            }
        }
    }

    cout << "LISIBLE " << k << " SUR " << N << endl;

    if(max_d < 0){
        cout << "HAUTEUR_MIN AUCUNE" << endl;
    } else{
        long long m = static_cast<long long>(ceil(2.0 * max_d * tan((A / 2.0) * PI / 180.0)));
        cout << "HAUTEUR_MIN " << m << endl;
    }

    return 0;
}