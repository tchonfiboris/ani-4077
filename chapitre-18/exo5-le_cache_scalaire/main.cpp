#include <array>
#include <iostream>

int main() {
    int K = 0;
    if (!(std::cin >> K)) {
        return 0;
    }

    // Cache par unité (état réel supposé par le cache TABLEAU)
    std::array<long long, 4> cache_tableau{{0LL, 0LL, 0LL, 0LL}};

    // État réel des 4 unités lorsque le cache SCALAIRE est utilisé
    std::array<long long, 4> real_units_scalar{{0LL, 0LL, 0LL, 0LL}};
    long long last_scalar_id = 0LL;

    long long total_emises_tableau = 0LL;
    long long total_emises_scalaire = 0LL;
    long long total_fausses = 0LL;

    for (int k = 1; k <= K; ++k) {
        std::array<long long, 4> req{{0LL, 0LL, 0LL, 0LL}};
        std::cin >> req[0] >> req[1] >> req[2] >> req[3];

        long long emises_tableau = 0LL;
        long long emises_scalaire = 0LL;

        for (int u = 0; u < 4; ++u) {
            const long long tex = req[static_cast<size_t>(u)];
            if (tex == 0LL) {
                continue;
            }

            // Mise à jour du cache TABLEAU
            if (cache_tableau[static_cast<size_t>(u)] != tex) {
                cache_tableau[static_cast<size_t>(u)] = tex;
                ++emises_tableau;
            }

            // Mise à jour du cache SCALAIRE et de l'état réel correspondant
            if (last_scalar_id != tex) {
                real_units_scalar[static_cast<size_t>(u)] = tex;
                last_scalar_id = tex;
                ++emises_scalaire;
            }
        }

        total_emises_tableau += emises_tableau;
        total_emises_scalaire += emises_scalaire;

        std::cout << "DESSIN " << k
                  << " TABLEAU " << emises_tableau
                  << " SCALAIRE " << emises_scalaire << "\n";

        // Vérification des unités demandées après le dessin (ordre croissant 0 -> 3)
        for (int u = 0; u < 4; ++u) {
            const long long wanted = req[static_cast<size_t>(u)];
            if (wanted == 0LL) {
                continue;
            }
            const long long actual = real_units_scalar[static_cast<size_t>(u)];
            if (actual != wanted) {
                std::cout << "UNITE " << u
                          << " LIT " << actual
                          << " AU LIEU DE " << wanted << "\n";
                ++total_fausses;
            }
        }
    }

    std::cout << "EMISES TABLEAU " << total_emises_tableau
              << " SCALAIRE " << total_emises_scalaire << "\n";
    std::cout << "FAUSSES " << total_fausses << "\n";

    return 0;
}
