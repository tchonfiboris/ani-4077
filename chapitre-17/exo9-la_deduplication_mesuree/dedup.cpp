#include <iostream>
#include <tuple>
#include <vector>

int main() {
    int K;
    if (!(std::cin >> K)) {
        return 0;
    }

    for (int k = 0; k < K; ++k) {
        long long d_raw;
        std::cin >> d_raw;

        const long long d = (d_raw < 1LL) ? 1LL : d_raw;
        const long long stride = d + 1LL;
        const long long s = stride * stride;
        const long long n = 6LL * d * d;

        using Triplet = std::tuple<long long, long long, long long>;
        std::vector<Triplet> unique_list;
        unique_list.reserve(static_cast<size_t>(s));

        long long linear_comparisons = 0;

        for (long long j = 0; j < d; ++j) {
            for (long long i = 0; i < d; ++i) {
                const long long a = j * stride + i + 1LL;
                const long long b = a + 1LL;
                const long long c = a + stride;
                const long long e = c + 1LL;

                const long long corners[6] = {a, c, e, a, e, b};

                for (long long x : corners) {
                    const Triplet target{x, x, 1LL};
                    bool found = false;

                    for (size_t idx = 0; idx < unique_list.size(); ++idx) {
                        ++linear_comparisons;
                        if (unique_list[idx] == target) {
                            found = true;
                            break;
                        }
                    }

                    if (!found) {
                        unique_list.push_back(target);
                    }
                }
            }
        }

        const long long r = linear_comparisons / n;

        std::cout << "PLAN " << d
                  << " SOMMETS " << s
                  << " COINS " << n
                  << " LINEAIRE " << linear_comparisons
                  << " HACHAGE " << n
                  << " RAPPORT " << r << "\n";
    }

    return 0;
}
