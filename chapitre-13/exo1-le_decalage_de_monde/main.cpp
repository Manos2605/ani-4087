#include <iostream>
#include <cmath>
#include <string>

using namespace std;

int main() {
    const double PI = 3.14159265358979323846;

    long long v, dz;
    cin >> v >> dz;

    int N;
    cin >> N;

    if (N == 0) {
        cout << "AUCUNE IMAGE" << endl;
        return 0;
    }

    double x = 0.0;
    double z = 0.0;
    double distance = 0.0;

    for (int i = 1; i <= N; i++) {
        long long lacet, tangage, sx, sy, dt;
        cin >> lacet >> tangage >> sx >> sy >> dt;

        string etat;

        // zone morte : on compare les carres, sans racine
        if (sx * sx + sy * sy < dz * dz) {
            etat = "ZONE_MORTE";
        } else {
            double lacetRad = lacet * PI / 180.0;
            double tangageRad = tangage * PI / 180.0;

            // avant du regard, composante verticale laissee de cote
            double fx = -sin(lacetRad) * cos(tangageRad);
            double fz = -cos(lacetRad) * cos(tangageRad);

            double longueur = sqrt(fx * fx + fz * fz);

            if (longueur <= 0.0001) {
                // regard exactement vertical : le garde-fou laisse le pas nul
                etat = "VERTICAL";
            } else {
                fx = fx / longueur;
                fz = fz / longueur;

                // droite dans le plan du sol, un quart de tour dans l'horizontal
                double rx = -fz;
                double rz = fx;

                double a = sqrt((double)(sx * sx + sy * sy)) / 1000.0;
                double m = (double)dz / 1000.0;
                double u = (a - m) / (1.0 - m);

                double d = (double)v * u * (double)dt / 1000.0;

                double nx = (double)sx / (1000.0 * a);
                double ny = (double)sy / (1000.0 * a);

                double px = (fx * ny + rx * nx) * d;
                double pz = (fz * ny + rz * nx) * d;

                x = x + px;
                z = z + pz;
                distance = distance + sqrt(px * px + pz * pz);

                etat = "MARCHE";
            }
        }

        cout << i << " " << llround(x) << " " << llround(z) << " " << etat << endl;
    }

    cout << "DISTANCE " << llround(distance) << endl;

    return 0;
}
