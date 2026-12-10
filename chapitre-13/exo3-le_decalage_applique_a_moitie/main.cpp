#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Objet {
    string nom;
    char type;
    long long x, y, z;
};

int main() {
    int N;
    cin >> N;

    long long ox = 0;
    long long oz = 0;

    for (int i = 0; i < N; i++) {
        long long dx, dz;
        cin >> dx >> dz;
        ox = ox + dx;
        oz = oz + dz;
    }

    long long tx, ty, tz;
    cin >> tx >> ty >> tz;

    int M;
    cin >> M;

    vector<Objet> objets(M);

    for (int i = 0; i < M; i++) {
        cin >> objets[i].nom >> objets[i].type
            >> objets[i].x >> objets[i].y >> objets[i].z;
    }

    cout << "DECALAGE " << ox << " " << oz << endl;

    if (M == 0) {
        cout << "AUCUN OBJET" << endl;
        return 0;
    }

    // la camera avance avec le decalage, dans les deux versions
    long long camX = tx + ox;
    long long camY = ty;
    long long camZ = tz + oz;

    vector<string> decroches;

    for (int i = 0; i < M; i++) {
        long long mondeJusteX, mondeJusteY, mondeJusteZ;
        long long mondeMoitieX, mondeMoitieY, mondeMoitieZ;

        if (objets[i].type == 'S') {
            mondeJusteX = objets[i].x + ox;
            mondeJusteY = objets[i].y;
            mondeJusteZ = objets[i].z + oz;

            mondeMoitieX = objets[i].x;
            mondeMoitieY = objets[i].y;
            mondeMoitieZ = objets[i].z;
        } else {
            // le decor ne recoit jamais le decalage
            mondeJusteX = objets[i].x;
            mondeJusteY = objets[i].y;
            mondeJusteZ = objets[i].z;

            mondeMoitieX = objets[i].x;
            mondeMoitieY = objets[i].y;
            mondeMoitieZ = objets[i].z;
        }

        long long justeX = mondeJusteX - camX;
        long long justeY = mondeJusteY - camY;
        long long justeZ = mondeJusteZ - camZ;

        long long moitieX = mondeMoitieX - camX;
        long long moitieY = mondeMoitieY - camY;
        long long moitieZ = mondeMoitieZ - camZ;

        cout << objets[i].nom
             << " JUSTE " << justeX << " " << justeY << " " << justeZ
             << " MOITIE " << moitieX << " " << moitieY << " " << moitieZ
             << endl;

        if (justeX != moitieX || justeY != moitieY || justeZ != moitieZ) {
            decroches.push_back(objets[i].nom);
        }
    }

    cout << "DECROCHES";
    if (decroches.empty()) {
        cout << " AUCUN";
    } else {
        for (int i = 0; i < (int)decroches.size(); i++) {
            cout << " " << decroches[i];
        }
    }
    cout << endl;

    return 0;
}
