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

// Décalage local (a, b) tourné de k quarts de tour.
// Pour k valant 0, 1, 2 puis 3 : (a, b), (b, -a), (-a, -b) puis (-b, a)
long long rotationX(long long a, long long b, long long k){
    if(k == 0){ return a; }
    if(k == 1){ return b; }
    if(k == 2){ return -a; }
    return -b;
}

long long rotationZ(long long a, long long b, long long k){
    if(k == 0){ return b; }
    if(k == 1){ return -a; }
    if(k == 2){ return -b; }
    return a;
}

// Le panneau est VU si F > 0 et si la valeur absolue de G est au plus F
bool estVu(long long x, long long z, long long hx, long long hz,
           long long avX, long long avZ, long long drX, long long drZ){
    long long vx = x - hx;
    long long vz = z - hz;
    long long F = vx * avX + vz * avZ;
    long long G = vx * drX + vz * drZ;

    return F > 0 && llabs(G) <= F;
}

int main(){
    long long mx, mz, bx, bz, tx, tz, ax, az;
    cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az;

    int N;
    cin >> N;

    // L'avant et la droite de la tête pour un lacet de 0, 1, 2 puis 3
    long long avX[4] = {0, -1, 0, 1};
    long long avZ[4] = {-1, 0, 1, 0};
    long long drX[4] = {1, 0, -1, 0};
    long long drZ[4] = {0, -1, 0, 1};

    // Les VU de chaque ancrage : MONDE, CORPS, MAIN, TETE
    int vusMonde = 0, vusCorps = 0, vusMain = 0, vusTete = 0;

    for(int t=1; t<=N; t++){
        long long hx, hz, hk, px, pz, pk;
        cin >> hx >> hz >> hk >> px >> pz >> pk;

        long long kTete = mod4(hk);
        long long kMain = mod4(pk);

        // Au monde, le panneau ne bouge pas
        long long xMonde = mx;
        long long zMonde = mz;

        // Au corps, il suit la position de la tête, jamais son lacet
        long long xCorps = hx + bx;
        long long zCorps = hz + bz;

        // À la main, le décalage tourne avec le lacet de la main
        long long xMain = px + rotationX(ax, az, kMain);
        long long zMain = pz + rotationZ(ax, az, kMain);

        // À la tête, le décalage tourne avec le lacet de la tête
        long long xTete = hx + rotationX(tx, tz, kTete);
        long long zTete = hz + rotationZ(tx, tz, kTete);

        bool vuMonde = estVu(xMonde, zMonde, hx, hz, avX[kTete], avZ[kTete], drX[kTete], drZ[kTete]);
        bool vuCorps = estVu(xCorps, zCorps, hx, hz, avX[kTete], avZ[kTete], drX[kTete], drZ[kTete]);
        bool vuMain = estVu(xMain, zMain, hx, hz, avX[kTete], avZ[kTete], drX[kTete], drZ[kTete]);
        bool vuTete = estVu(xTete, zTete, hx, hz, avX[kTete], avZ[kTete], drX[kTete], drZ[kTete]);

        if(vuMonde){ vusMonde++; }
        if(vuCorps){ vusCorps++; }
        if(vuMain){ vusMain++; }
        if(vuTete){ vusTete++; }

        cout << t << " MONDE " << xMonde << " " << zMonde << " " << (vuMonde ? "VU" : "HORS") << endl;
        cout << t << " CORPS " << xCorps << " " << zCorps << " " << (vuCorps ? "VU" : "HORS") << endl;
        cout << t << " MAIN " << xMain << " " << zMain << " " << (vuMain ? "VU" : "HORS") << endl;
        cout << t << " TETE " << xTete << " " << zTete << " " << (vuTete ? "VU" : "HORS") << endl;
    }

    cout << "VU MONDE " << vusMonde << " CORPS " << vusCorps
         << " MAIN " << vusMain << " TETE " << vusTete << endl;

    return 0;
}