#include <iostream>
#include <cmath>
#include <vector>

using namespace std;

// Produit vectoriel (B - A) x (C - A), en vue de dessus
long long cross(long long ax, long long az, long long bx, long long bz, long long cx, long long cz){
    return (bx - ax) * (cz - az) - (bz - az) * (cx - ax);
}

// Le point P est-il sur le segment AB, en supposant les points alignés
bool surSegment(long long ax, long long az, long long bx, long long bz, long long px, long long pz){
    return min(ax, bx) <= px && px <= max(ax, bx) &&
           min(az, bz) <= pz && pz <= max(az, bz);
}

// Les segments AB et CD se coupent ou se touchent, bouts compris
bool seCroisent(long long ax, long long az, long long bx, long long bz,
                long long cx, long long cz, long long dx, long long dz){
    long long o1 = cross(ax, az, bx, bz, cx, cz);
    long long o2 = cross(ax, az, bx, bz, dx, dz);
    long long o3 = cross(cx, cz, dx, dz, ax, az);
    long long o4 = cross(cx, cz, dx, dz, bx, bz);

    if((o1 > 0 && o2 < 0) || (o1 < 0 && o2 > 0)){
        if((o3 > 0 && o4 < 0) || (o3 < 0 && o4 > 0)){
            return true;
        }
    }

    // Points alignés : on regarde si un bout tombe sur l'autre segment
    if(o1 == 0 && surSegment(ax, az, bx, bz, cx, cz)){ return true; }
    if(o2 == 0 && surSegment(ax, az, bx, bz, dx, dz)){ return true; }
    if(o3 == 0 && surSegment(cx, cz, dx, dz, ax, az)){ return true; }
    if(o4 == 0 && surSegment(cx, cz, dx, dz, bx, bz)){ return true; }

    return false;
}

int main(){
    long long e, sx, sz;
    cin >> e >> sx >> sz;

    int W;
    cin >> W;

    vector<long long> x1(W), z1(W), x2(W), z2(W);
    for(int j=0; j<W; j++){
        cin >> x1[j] >> z1[j] >> x2[j] >> z2[j];
    }

    int N;
    cin >> N;

    long long sautMax1 = 0;
    long long sautMax3 = 0;
    long long v1Prec = 0, v3Prec = 0;

    for(int i=1; i<=N; i++){
        long long lx, lz;
        cin >> lx >> lz;

        // Les trois cibles : la source, puis (sx + e, sz), puis (sx, sz + e)
        long long cibleX[3] = {sx, sx + e, sx};
        long long cibleZ[3] = {sz, sz, sz + e};

        int b3 = 0;

        for(int r=0; r<3; r++){
            // Un rayon est bloqué s'il coupe ou touche au moins un mur
            bool bloque = false;
            for(int j=0; j<W; j++){
                if(seCroisent(lx, lz, cibleX[r], cibleZ[r], x1[j], z1[j], x2[j], z2[j])){
                    bloque = true;
                }
            }
            if(bloque){
                b3++;
            }
        }

        // Le rayon seul est le premier
        int b1 = 0;
        for(int j=0; j<W; j++){
            if(seCroisent(lx, lz, cibleX[0], cibleZ[0], x1[j], z1[j], x2[j], z2[j])){
                b1 = 1;
            }
        }

        // En millièmes
        long long v1 = 1000 - 700 * b1;
        long long c1 = 1000 - 900 * b1;
        long long v3 = llround(1000.0 - 700.0 * b3 / 3.0);
        long long c3 = 1000 - 300 * b3;

        cout << i << " UN " << b1 << " " << v1 << " " << c1
             << " TROIS " << b3 << " " << v3 << " " << c3 << endl;

        if(i > 1){
            long long saut1 = llabs(v1 - v1Prec);
            long long saut3 = llabs(v3 - v3Prec);
            if(saut1 > sautMax1){ sautMax1 = saut1; }
            if(saut3 > sautMax3){ sautMax3 = saut3; }
        }
        v1Prec = v1;
        v3Prec = v3;
    }

    cout << "SAUT_MAX UN " << sautMax1 << " TROIS " << sautMax3 << endl;

    return 0;
}