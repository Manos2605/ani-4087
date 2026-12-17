#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double cx, cy, zp, W, H;
    cin >> cx >> cy >> zp >> W >> H;

    long long PX, PY;
    cin >> PX >> PY;

    int R;
    cin >> R;

    int touches = 0;

    for(int i=1; i<=R; i++){
        double ox, oy, oz, dx, dy, dz;
        cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Les trois refus, dans l'ordre, avant tout calcul
        if(oz <= zp){
            cout << i << " DOS" << endl;
        } else if(dz == 0){
            cout << i << " PARALLELE" << endl;
        } else if(dz > 0){
            cout << i << " OPPOSE" << endl;
        } else {
            // t en nombre à virgule
            double t = (zp - oz) / dz;
            double x = ox + t * dx;
            double y = oy + t * dy;

            // u va de 0 au bord gauche à 1 au bord droit
            // v va de 0 en haut à 1 en bas
            double u = (x - (cx - W / 2.0)) / W;
            double v = ((cy + H / 2.0) - y) / H;

            // Le bord droit et le bord bas sont exclus
            if(u < 0 || u >= 1 || v < 0 || v >= 1){
                cout << i << " HORS" << endl;
            } else {
                long long col = static_cast<long long>(floor(u * PX));
                long long lig = static_cast<long long>(floor(v * PY));
                cout << i << " PIXEL " << col << " " << lig << endl;
                touches++;
            }
        }
    }

    cout << "TOUCHES " << touches << " SUR " << R << endl;

    return 0;
}