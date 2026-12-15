#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    double L, C;
    int N, k=0;

    cin >> L >> C;
    cin >> N;

    const double PI = acos(-1.0);

    // La densité
    double D = L / C;
    // L'angle minimal pour 20 pixels
    double A = 20.0 / D;

    for(int i=0; i<N; i++){
        long h, d;
        cin >> h >> d;

        // Calcule l'angle couvert a en degrés
        double a = 2.0 * atan(h / (2.0 * d)) * 180.0 / PI;

        // Calcule le nombre de pixels couverts
        double p = a * D;

        // Calcule la hauteur minimale m
        long m = static_cast<long>(ceil(2.0 * d * tan((A / 2.0) * PI / 180.0)));

        if(p < 12){
            cout << h << " " << d << " " << fixed << setprecision(1) << p << " " << "ILLISIBLE" << " " << m << endl;
        } else if(p < 20){
            cout << h << " " << d << " " << fixed << setprecision(1) << p << " " << "PENIBLE" << " " << m << endl;
        } else{
            cout << h << " " << d << " " << fixed << setprecision(1) << p << " " << "LISIBLE" << " " << m << endl;
            k++;
        }
    }

    cout << "LISIBLES " << k << " SUR " << N << endl;

    return 0;
}