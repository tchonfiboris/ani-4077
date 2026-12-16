#include <iostream>
#include <string>
#include <vector>

namespace {

struct PlanStats {
    long long d = 1;
    long long sommets = 0;
    long long triangles = 0;
    long long octets = 0;
};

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

    std::vector<PlanStats> plans(static_cast<size_t>(K));

    for (int i = 0; i < K; ++i) {
        long long d_raw;
        std::cin >> d_raw;

        const long long d = (d_raw < 1) ? 1LL : d_raw;
        const long long s = (d + 1LL) * (d + 1LL);
        const long long t = 2LL * d * d;
        const long long o = 44LL * s + 6LL * t;

        plans[static_cast<size_t>(i)] = PlanStats{d, s, t, o};

        std::cout << "PLAN " << d
                  << " SOMMETS " << s
                  << " TRIANGLES " << t
                  << " OCTETS " << o;

        const long long last_vertex = s - 1LL;
        if (last_vertex > 65535LL) {
            const long long r = last_vertex % 65536LL;
            std::cout << " INDEX DEBORDE " << r << "\n";
        } else {
            std::cout << " INDEX OK\n";
        }
    }

    const PlanStats& first = plans.front();
    const PlanStats& last = plans.back();

    const long long growth_s = static_cast<long long>((static_cast<__int128>(last.sommets) * 100) / first.sommets);
    const long long growth_t = static_cast<long long>((static_cast<__int128>(last.triangles) * 100) / first.triangles);
    const long long growth_o = static_cast<long long>((static_cast<__int128>(last.octets) * 100) / first.octets);

    std::cout << "CROISSANCE SOMMETS " << growth_s
              << " TRIANGLES " << growth_t
              << " OCTETS " << growth_o << "\n";

    std::string fastest = "SOMMETS";
    long long best_growth = growth_s;

    if (growth_t > best_growth) {
        best_growth = growth_t;
        fastest = "TRIANGLES";
    }
    if (growth_o > best_growth) {
        best_growth = growth_o;
        fastest = "OCTETS";
    }

    std::cout << "PLUS RAPIDE " << fastest << "\n";

    return 0;
}