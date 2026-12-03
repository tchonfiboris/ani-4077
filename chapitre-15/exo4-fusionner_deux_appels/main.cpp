#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <unordered_set>

struct Objet {
    std::string nom;
    std::string espace;
    long long nuanceur;
    long long texture;
};

struct ResultatLiaisons {
    long long demandees;
    long long emises;
    long long programmes;
    long long textures;
};

int rang_espace(const std::string& espace) {
    return (espace == "MONDE") ? 0 : 1;
}

ResultatLiaisons simuler_liaisons(const std::vector<Objet>& objets, const std::vector<int>& ordre) {
    long long n = static_cast<long long>(objets.size());
    long long demandees = 1 + 3 * n; // 1 liaison de cible non émise + 3 liaisons par dessin
    long long programmes = 0;
    long long textures = 0;
    long long emises = 0;

    long long cache_prog = 0;
    long long cache_tex = 0;
    long long cache_vao = 0;

    for (int idx : ordre) {
        const Objet& obj = objets[static_cast<std::size_t>(idx)];

        if (obj.nuanceur != cache_prog) {
            cache_prog = obj.nuanceur;
            ++programmes;
            ++emises;
        }

        if (obj.texture != cache_tex) {
            cache_tex = obj.texture;
            ++textures;
            ++emises;
        }

        const long long vao_requis = 1;
        if (vao_requis != cache_vao) {
            cache_vao = vao_requis;
            ++emises;
        }
    }

    return {demandees, emises, programmes, textures};
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Objet> objets(static_cast<std::size_t>(n));
    std::unordered_set<long long> nuanceurs_distincts;
    std::unordered_set<long long> textures_distinctes;

    for (int i = 0; i < n; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture;
        nuanceurs_distincts.insert(objets[i].nuanceur);
        textures_distinctes.insert(objets[i].texture);
    }

    std::vector<int> ordre_immediat(static_cast<std::size_t>(n));
    std::iota(ordre_immediat.begin(), ordre_immediat.end(), 0);

    std::vector<int> ordre_differe = ordre_immediat;
    std::stable_sort(ordre_differe.begin(), ordre_differe.end(), [&](int a, int b) {
        const Objet& oa = objets[static_cast<std::size_t>(a)];
        const Objet& ob = objets[static_cast<std::size_t>(b)];

        int ea = rang_espace(oa.espace);
        int eb = rang_espace(ob.espace);
        if (ea != eb) {
            return ea < eb;
        }
        if (oa.nuanceur != ob.nuanceur) {
            return oa.nuanceur < ob.nuanceur;
        }
        return oa.texture < ob.texture;
    });

    ResultatLiaisons immediat = simuler_liaisons(objets, ordre_immediat);
    ResultatLiaisons differe = simuler_liaisons(objets, ordre_differe);

    long long nb_prog_distincts = static_cast<long long>(nuanceurs_distincts.size());
    long long nb_tex_distincts = static_cast<long long>(textures_distinctes.size());

    bool plancher_atteint = (differe.programmes == nb_prog_distincts) &&
                            (differe.textures == nb_tex_distincts);

    long long interface_avant_monde = 0;
    bool premier_interface_vu = false;
    for (int i = 0; i < n; ++i) {
        if (objets[i].espace == "INTERFACE") {
            premier_interface_vu = true;
        } else if (premier_interface_vu && objets[i].espace == "MONDE") {
            ++interface_avant_monde;
        }
    }

    std::cout << "IMMEDIAT DEMANDEES " << immediat.demandees
              << " EMISES " << immediat.emises
              << " PROGRAMMES " << immediat.programmes
              << " TEXTURES " << immediat.textures << std::endl;

    std::cout << "DIFFERE DEMANDEES " << differe.demandees
              << " EMISES " << differe.emises
              << " PROGRAMMES " << differe.programmes
              << " TEXTURES " << differe.textures << std::endl;

    std::cout << "DISTINCTS PROGRAMMES " << nb_prog_distincts
              << " TEXTURES " << nb_tex_distincts << std::endl;

    std::cout << "PLANCHER ATTEINT " << (plancher_atteint ? "OUI" : "NON") << std::endl;

    std::cout << "INTERFACE AVANT MONDE " << interface_avant_monde << std::endl;

    return 0;
}