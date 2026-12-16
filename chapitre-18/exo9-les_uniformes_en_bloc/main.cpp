#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>

namespace {

long long count_changes_unsorted(long long O, long long P) {
    if (O <= 0LL) {
        return 0LL;
    }
    if (P <= 1LL) {
        return 1LL;
    }
    // Le premier objet (j = 0, matériau 0) déclenche un changement ;
    // ensuite, chaque objet suivant a pour matériau (j % P) != ((j - 1) % P).
    return O;
}

long long count_changes_sorted(long long O, long long P) {
    if (O <= 0LL) {
        return 0LL;
    }
    // Regroupés par matériau, les objets présents ne produisent qu'un changement
    // par matériau distinct effectivement présent (au plus min(O, P)).
    return std::min(O, P);
}

} // namespace

int main() {
    int K = 0;
    if (!(std::cin >> K)) {
        return 0;
    }

    for (int k = 0; k < K; ++k) {
        long long O = 0LL;
        long long P = 1LL;
        long long m = 0LL;
        long long s = 0LL;
        std::string ordre;

        std::cin >> O >> P >> m >> s >> ordre;

        const long long avant = O * (1LL + m + s);

        const long long changes = (ordre == "TRI")
                                    ? count_changes_sorted(O, P)
                                    : count_changes_unsorted(O, P);
        const long long apres = O + changes;

        if (apres == 0LL) {
            std::printf("SCENE %lld %lld AVANT %lld APRES %lld GAIN AUCUN\n",
                        O, P, avant, apres);
        } else {
            const double gain = static_cast<double>(avant) / static_cast<double>(apres);
            std::printf("SCENE %lld %lld AVANT %lld APRES %lld GAIN %.2f\n",
                        O, P, avant, apres, gain);
        }
    }

    return 0;
}

