#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

struct Objet {
    std::string nom;
    unsigned long long espace;
    unsigned long long nuanceur;
    unsigned long long texture;
    unsigned long long cle;
    int rang_entree;
    bool deborde;
};

unsigned long long masque_bits(int bits) {
    if (bits >= 64) {
        return ~0ULL;
    }
    return (1ULL << bits) - 1ULL;
}

bool doit_passer_apres(const Objet& a, const Objet& b) {
    if (a.espace != b.espace) {
        return a.espace > b.espace;
    }
    if (a.nuanceur != b.nuanceur) {
        return a.nuanceur > b.nuanceur;
    }
    return a.texture > b.texture;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int be, bn, bt, n;
    if (!(std::cin >> be >> bn >> bt >> n)) {
        return 0;
    }

    unsigned long long mask_e = masque_bits(be);
    unsigned long long mask_n = masque_bits(bn);
    unsigned long long mask_t = masque_bits(bt);

    std::vector<Objet> objets(static_cast<std::size_t>(n));
    long long debordements = 0;

    for (int i = 0; i < n; ++i) {
        Objet& o = objets[static_cast<std::size_t>(i)];
        std::cin >> o.nom >> o.espace >> o.nuanceur >> o.texture;
        o.rang_entree = i;

        bool deb_e = (o.espace > mask_e);
        bool deb_n = (o.nuanceur > mask_n);
        bool deb_t = (o.texture > mask_t);
        o.deborde = deb_e || deb_n || deb_t;
        if (o.deborde) {
            ++debordements;
        }

        unsigned long long re = o.espace & mask_e;
        unsigned long long rn = o.nuanceur & mask_n;
        unsigned long long rt = o.texture & mask_t;

        o.cle = (re << (bn + bt)) | (rn << bt) | rt;

        std::cout << o.nom << " CLE "
                  << std::hex << std::nouppercase << std::setw(8) << std::setfill('0')
                  << (o.cle & 0xFFFFFFFFULL)
                  << std::dec << std::endl;
    }

    if (n == 0) {
        std::cout << "BULLES AUCUN" << std::endl;
        std::cout << "CLE AUCUN" << std::endl;
        std::cout << "COMPARAISONS 0 ECHANGES 0" << std::endl;
        std::cout << "MEME ORDRE OUI" << std::endl;
        std::cout << "DEBORDEMENTS 0" << std::endl;
        return 0;
    }

    // Tri à bulles sur les valeurs entières non réduites
    std::vector<Objet> bulles = objets;
    long long comparaisons = 0;
    long long echanges = 0;

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            ++comparaisons;
            if (doit_passer_apres(bulles[static_cast<std::size_t>(j)],
                                  bulles[static_cast<std::size_t>(j + 1)])) {
                std::swap(bulles[static_cast<std::size_t>(j)],
                          bulles[static_cast<std::size_t>(j + 1)]);
                ++echanges;
            }
        }
    }

    // Tri stable par clé croissante
    std::vector<Objet> par_cle = objets;
    std::stable_sort(par_cle.begin(), par_cle.end(), [](const Objet& a, const Objet& b) {
        return a.cle < b.cle;
    });

    bool meme_ordre = true;
    for (int i = 0; i < n; ++i) {
        if (bulles[static_cast<std::size_t>(i)].nom != par_cle[static_cast<std::size_t>(i)].nom) {
            meme_ordre = false;
            break;
        }
    }

    std::cout << "BULLES";
    for (const Objet& o : bulles) {
        std::cout << " " << o.nom;
    }
    std::cout << std::endl;

    std::cout << "CLE";
    for (const Objet& o : par_cle) {
        std::cout << " " << o.nom;
    }
    std::cout << std::endl;

    std::cout << "COMPARAISONS " << comparaisons << " ECHANGES " << echanges << std::endl;
    std::cout << "MEME ORDRE " << (meme_ordre ? "OUI" : "NON") << std::endl;
    std::cout << "DEBORDEMENTS " << debordements << std::endl;

    return 0;
}