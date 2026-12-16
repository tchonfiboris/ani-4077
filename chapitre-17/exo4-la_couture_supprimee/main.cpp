#include <iostream>
#include <vector>

int main() {
    long long m, p, L, S;
    if (!(std::cin >> m >> p >> L >> S)) {
        return 0;
    }

    const long long sommets_avec = (m + 1) * (p + 1);
    const long long sommets_sans = m * (p + 1);
    const long long sommets_economises = sommets_avec - sommets_sans;
    const long long economie_octets = 44LL * sommets_economises;

    const long long denom = m * S;

    std::vector<long long> tex_avec(static_cast<size_t>(S));
    std::vector<long long> tex_sans(static_cast<size_t>(S));

    for (long long k = 0; k < S; ++k) {
        tex_avec[static_cast<size_t>(k)] = (L * ((m - 1) * S + k)) / denom;
        tex_sans[static_cast<size_t>(k)] = (L * (m - 1) * (S - k)) / denom;
    }

    const long long premier_avec = tex_avec.front();
    const long long dernier_avec = tex_avec.back();
    const long long parcourus_avec = dernier_avec - premier_avec;

    const long long premier_sans = tex_sans.front();
    const long long dernier_sans = tex_sans.back();
    const long long parcourus_sans = premier_sans - dernier_sans;

    const char* sens_sans = (dernier_sans < premier_sans) ? "INVERSE" : "DROIT";

    std::cout << "SOMMETS AVEC " << sommets_avec << " SANS " << sommets_sans << "\n";
    std::cout << "ECONOMIE OCTETS " << economie_octets << "\n";

    std::cout << "AVEC";
    for (long long v : tex_avec) {
        std::cout << " " << v;
    }
    std::cout << "\n";

    std::cout << "SANS";
    for (long long v : tex_sans) {
        std::cout << " " << v;
    }
    std::cout << "\n";

    std::cout << "PARCOURUS AVEC " << parcourus_avec << " SANS " << parcourus_sans << "\n";
    std::cout << "SENS SANS " << sens_sans << "\n";

    return 0;
}
