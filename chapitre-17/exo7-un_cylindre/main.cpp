#include <iostream>
#include <string>
#include <vector>

int main() {
    int K;
    if (!(std::cin >> K)) {
        return 0;
    }

    if (K <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int k = 0; k < K; ++k) {
        int m_raw;
        std::string mode;
        std::cin >> m_raw >> mode;

        const int m = (m_raw < 3) ? 3 : m_raw;

        // Points (positions) :
        // [0 .. m-1]         : cercle du bas
        // [m .. 2m-1]        : cercle du haut
        // [2m]               : centre du couvercle du bas
        // [2m + 1]           : centre du couvercle du haut
        const int bot_center = 2 * m;
        const int top_center = 2 * m + 1;
        const int q = 2 * m + 2;

        std::vector<long long> point_vertex_count(static_cast<size_t>(q), 0LL);

        // Sommets du côté
        if (mode == "LISSE") {
            // Deux anneaux de m + 1 sommets (couture : méridien m -> méridien 0)
            for (int i = 0; i <= m; ++i) {
                const int p_idx = i % m;
                ++point_vertex_count[static_cast<size_t>(p_idx)];         // bas
                ++point_vertex_count[static_cast<size_t>(m + p_idx)];     // haut
            }
        } else {
            // FACETTES : chaque face latérale possède ses 4 sommets propres
            for (int i = 0; i < m; ++i) {
                const int i_next = (i + 1) % m;
                ++point_vertex_count[static_cast<size_t>(i)];             // bas gauche
                ++point_vertex_count[static_cast<size_t>(i_next)];        // bas droit
                ++point_vertex_count[static_cast<size_t>(m + i)];         // haut gauche
                ++point_vertex_count[static_cast<size_t>(m + i_next)];    // haut droit
            }
        }

        // Sommets des deux couvercles (aucun sommet partagé avec le côté)
        ++point_vertex_count[static_cast<size_t>(bot_center)];
        ++point_vertex_count[static_cast<size_t>(top_center)];
        for (int i = 0; i < m; ++i) {
            ++point_vertex_count[static_cast<size_t>(i)];             // bord couvercle bas
            ++point_vertex_count[static_cast<size_t>(m + i)];         // bord couvercle haut
        }

        long long s = 0;
        long long doubles = 0;
        long long triples = 0;

        for (long long cnt : point_vertex_count) {
            s += cnt;
            if (cnt == 2LL) {
                ++doubles;
            } else if (cnt == 3LL) {
                ++triples;
            }
        }

        // Triangles : 2m pour le côté + m pour chaque couvercle = 4m
        const long long t = 4LL * static_cast<long long>(m);
        const long long o = 44LL * s + 6LL * t;

        std::cout << "CYLINDRE " << m << " " << mode
                  << " SOMMETS " << s
                  << " POSITIONS " << q
                  << " DOUBLES " << doubles
                  << " TRIPLES " << triples
                  << " TRIANGLES " << t
                  << " OCTETS " << o << "\n";
    }

    return 0;
}
