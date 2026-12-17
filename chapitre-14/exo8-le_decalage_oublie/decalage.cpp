#include <iostream>
#include <cmath>

using namespace std;

// Ramène un lacet entre 0 et 3 par le reste positif de sa division par 4
long long mod4(long long k){
    long long r = k % 4;
    if(r < 0){
        r += 4;
    }
    return r;
}

// La droite de la tête pour un lacet de 0, 1, 2 puis 3
long long droiteX(long long k){
    if(k == 0){ return 1; }
    if(k == 1){ return 0; }
    if(k == 2){ return -1; }
    return 0;
}

long long droiteZ(long long k){
    if(k == 0){ return 0; }
    if(k == 1){ return -1; }
    if(k == 2){ return 0; }
    return 1;
}

// Le côté de la source : DROITE, GAUCHE ou AXE
string cote(long long vx, long long vz, long long k){
    long long R = vx * droiteX(k) + vz * droiteZ(k);
    if(R > 0){
        return "DROITE";
    }
    if(R < 0){
        return "GAUCHE";
    }
    return "AXE";
}

int main(){
    long long sx, sz;
    cin >> sx >> sz;

    int N;
    cin >> N;

    // Le décalage de monde vaut (0, 0) au départ
    long long ox = 0, oz = 0;

    long long ecartMax = 0;

    for(int t=1; t<=N; t++){
        long long hx, hz, k, mx, mz;
        cin >> hx >> hz >> k >> mx >> mz;

        // On ajoute le déplacement au décalage avant tout autre calcul
        ox = ox + mx;
        oz = oz + mz;

        // L'auditeur AVEC est à la position de la tête plus le décalage
        long long vxAVEC = sx - (hx + ox);
        long long vzAVEC = sz - (hz + oz);
        long long distAVEC = static_cast<long long>(sqrt(static_cast<double>(vxAVEC * vxAVEC + vzAVEC * vzAVEC)));

        // L'auditeur SANS est à la position de la tête seule : l'oubli
        long long vxSANS = sx - hx;
        long long vzSANS = sz - hz;
        long long distSANS = static_cast<long long>(sqrt(static_cast<double>(vxSANS * vxSANS + vzSANS * vzSANS)));

        long long kk = mod4(k);

        string coteAVEC = cote(vxAVEC, vzAVEC, kk);
        string coteSANS = cote(vxSANS, vzSANS, kk);

        long long ecart = llabs(distAVEC - distSANS);
        if(ecart > ecartMax){
            ecartMax = ecart;
        }

        cout << t << " AVEC " << distAVEC << " " << coteAVEC
             << " SANS " << distSANS << " " << coteSANS << endl;
    }

    cout << "ECART_MAX " << ecartMax << endl;

    return 0;
}