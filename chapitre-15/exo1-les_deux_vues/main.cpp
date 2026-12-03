#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

struct Objet {
    std::string nom;
    std::string espace;
    long long nuanceur;
    long long texture;
    int rang_sans; // ordre de soumission (0..N-1)
    int rang_avec; // rang dans l'ordre trié (0..N-1)
};

int rang_espace(const std::string& espace) {
    return (espace == "MONDE") ? 0 : 1;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUN" << std::endl;
        return 0;
    }

    std::vector<Objet> objets(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture;
        objets[i].rang_sans = i;
        objets[i].rang_avec = 0;
    }

    // Indices triés de manière stable selon (espace, nuanceur, texture)
    std::vector<int> indices(static_cast<std::size_t>(n));
    std::iota(indices.begin(), indices.end(), 0);

    std::stable_sort(indices.begin(), indices.end(), [&](int idx_a, int idx_b) {
        const Objet& a = objets[idx_a];
        const Objet& b = objets[idx_b];

        int ea = rang_espace(a.espace);
        int eb = rang_espace(b.espace);
        if (ea != eb) {
            return ea < eb;
        }
        if (a.nuanceur != b.nuanceur) {
            return a.nuanceur < b.nuanceur;
        }
        return a.texture < b.texture;
    });

    for (int rang = 0; rang < n; ++rang) {
        objets[indices[static_cast<std::size_t>(rang)]].rang_avec = rang;
    }

    for (int i = 0; i < n; ++i) {
        long long teinte = (n == 1) ? 0 : (static_cast<long long>(objets[i].rang_avec) * 100) / (n - 1);
        std::cout << objets[i].nom << " SANS " << objets[i].rang_sans
                  << " AVEC " << objets[i].rang_avec
                  << " TEINTE " << teinte << std::endl;
    }

    int sauts = 0;
    for (int i = 0; i + 1 < n; ++i) {
        if (objets[i + 1].rang_avec != objets[i].rang_avec + 1) {
            ++sauts;
        }
    }

    const std::string& dernier_nom = objets[indices[static_cast<std::size_t>(n - 1)]].nom;

    std::cout << "SAUTS " << sauts << std::endl;
    std::cout << "DERNIER " << dernier_nom << std::endl;

    return 0;
}