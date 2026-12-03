#include <iostream>
#include <vector>
#include <string>

struct Objet {
    std::string nom;
    std::string espace;
    long long x;
    long long y;
    long long l;
    long long h;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long x0, y0, vx, vy, z;
    if (!(std::cin >> x0 >> y0 >> vx >> vy >> z)) {
        return 0;
    }

    int k;
    if (!(std::cin >> k)) {
        return 0;
    }

    std::vector<long long> instants(static_cast<std::size_t>(k));
    for (int i = 0; i < k; ++i) {
        std::cin >> instants[static_cast<std::size_t>(i)];
    }

    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Objet> objets(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::cin >> objets[static_cast<std::size_t>(i)].nom
                  >> objets[static_cast<std::size_t>(i)].espace
                  >> objets[static_cast<std::size_t>(i)].x
                  >> objets[static_cast<std::size_t>(i)].y
                  >> objets[static_cast<std::size_t>(i)].l
                  >> objets[static_cast<std::size_t>(i)].h;
    }

    for (int i = 0; i < k; ++i) {
        long long t = instants[static_cast<std::size_t>(i)];
        long long cx = x0 + vx * t;
        long long cy = y0 + vy * t;

        std::cout << "T " << t << std::endl;

        long long dessines = 0;
        long long evites = 0;

        for (int j = 0; j < n; ++j) {
            const Objet& obj = objets[static_cast<std::size_t>(j)];
            long long xp = obj.x;
            long long yp = obj.y;
            long long lp = obj.l;
            long long hp = obj.h;

            if (obj.espace == "MONDE") {
                xp = ((obj.x - cx) * z) / 100;
                yp = ((obj.y - cy) * z) / 100;
                lp = (obj.l * z) / 100;
                hp = (obj.h * z) / 100;
            }

            bool visible = (xp + lp > -1000) &&
                           (xp - lp < 1000) &&
                           (yp + hp > -1000) &&
                           (yp - hp < 1000);

            if (visible) {
                std::cout << obj.nom << " " << xp << " " << yp << " VISIBLE" << std::endl;
                ++dessines;
            } else {
                std::cout << obj.nom << " " << xp << " " << yp << " HORS" << std::endl;
                ++evites;
            }
        }

        std::cout << "DESSINES " << dessines << " EVITES " << evites << std::endl;
    }

    return 0;
}