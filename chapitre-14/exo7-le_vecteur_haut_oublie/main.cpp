#include <iostream>

using namespace std;

int main(){
    int N;
    cin >> N;

    int incomplets = 0;

    for(int i=1; i<=N; i++){
        long long fx, fy, fz;
        long long ux, uy, uz;
        long long sx, sy, sz;
        cin >> fx >> fy >> fz;
        cin >> ux >> uy >> uz;
        cin >> sx >> sy >> sz;

        // La droite est le produit vectoriel r = f x u, dans cet ordre
        long long rx = fy * uz - fz * uy;
        long long ry = fz * ux - fx * uz;
        long long rz = fx * uy - fy * ux;

        string cote, haut, avant;

        // On teste la droite nulle avant de chercher un côté
        if(rx == 0 && ry == 0 && rz == 0){
            cote = "SANS_DROITE";
        } else {
            long long R = sx * rx + sy * ry + sz * rz;
            if(R > 0){
                cote = "DROITE";
            } else if(R < 0){
                cote = "GAUCHE";
            } else {
                cote = "MILIEU";
            }
        }

        if(ux == 0 && uy == 0 && uz == 0){
            haut = "INCONNU";
        } else {
            long long U = sx * ux + sy * uy + sz * uz;
            if(U > 0){
                haut = "DESSUS";
            } else if(U < 0){
                haut = "DESSOUS";
            } else {
                haut = "NIVEAU";
            }
        }

        long long F = sx * fx + sy * fy + sz * fz;
        if(F > 0){
            avant = "DEVANT";
        } else if(F < 0){
            avant = "DERRIERE";
        } else {
            avant = "TRAVERS";
        }

        // Un auditeur incomplet une seule fois
        if((rx == 0 && ry == 0 && rz == 0) || (ux == 0 && uy == 0 && uz == 0)){
            incomplets++;
        }

        cout << i << " " << cote << " " << haut << " " << avant << endl;
    }

    cout << "INCOMPLETS " << incomplets << " SUR " << N << endl;

    return 0;
}