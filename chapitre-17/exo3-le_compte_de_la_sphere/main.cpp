#include <iostream>
#include <vector>

namespace {

long long point_id_for_vertex(int i, int j, int m, int p) {
    if (j == 0) {
        return 0LL; // Pôle nord
    }
    if (j == p) {
        return 1LL; // Pôle sud
    }
    const int effective_i = (i == m) ? 0 : i;
    // Après les 2 pôles, chaque rangée intermédiaire (j de 1 à p - 1) possède m points distincts
    return 2LL + static_cast<long long>(j - 1) * static_cast<long long>(m) + static_cast<long long>(effective_i);
}

bool is_flat_triangle(long long pa, long long pb, long long pc) {
    return (pa == pb) || (pb == pc) || (pa == pc);
}

} // namespace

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
        int m_raw, p_raw;
        std::cin >> m_raw >> p_raw;

        const int m = (m_raw < 3) ? 3 : m_raw;
        const int p = (p_raw < 2) ? 2 : p_raw;

        const long long v = static_cast<long long>(p + 1) * static_cast<long long>(m + 1);
        const long long q = 2LL + static_cast<long long>(p - 1) * static_cast<long long>(m);
        const long long t = 2LL * static_cast<long long>(p) * static_cast<long long>(m);

        const int cols = m + 1;
        std::vector<long long> vertex_to_point(static_cast<size_t>(v));
        for (int j = 0; j <= p; ++j) {
            for (int i = 0; i <= m; ++i) {
                const int idx = j * cols + i;
                vertex_to_point[static_cast<size_t>(idx)] = point_id_for_vertex(i, j, m, p);
            }
        }

        long long plats = 0;
        for (int j = 0; j <= p - 1; ++j) {
            for (int i = 0; i <= m - 1; ++i) {
                const int a = j * cols + i;
                const int b = a + cols;

                const long long pa = vertex_to_point[static_cast<size_t>(a)];
                const long long pb = vertex_to_point[static_cast<size_t>(b)];
                const long long pb1 = vertex_to_point[static_cast<size_t>(b + 1)];
                const long long pa1 = vertex_to_point[static_cast<size_t>(a + 1)];

                if (is_flat_triangle(pa, pb, pb1)) {
                    ++plats;
                }
                if (is_flat_triangle(pa, pb1, pa1)) {
                    ++plats;
                }
            }
        }

        std::cout << "SPHERE " << m << " " << p
                  << " SOMMETS " << v
                  << " POSITIONS " << q
                  << " TRIANGLES " << t
                  << " PLATS " << plats << "\n";
    }

    return 0;
}
