#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Dessin {
    std::string nuanceur;
    std::vector<std::string> uniformes;
};

struct Compteurs {
    long long recherches = 0;
    long long cache = 0;
    long long envois = 0;
};

void poser_uniforme(const std::string& nuanceur,
                    const std::string& nom_uniforme,
                    const std::unordered_map<std::string, std::unordered_set<std::string>>& declares,
                    std::unordered_map<std::string, std::unordered_set<std::string>>& cache_emplacements,
                    Compteurs& compteurs) {
    std::unordered_set<std::string>& connus = cache_emplacements[nuanceur];
    if (connus.find(nom_uniforme) == connus.end()) {
        ++compteurs.recherches;
        connus.insert(nom_uniforme);
    } else {
        ++compteurs.cache;
    }

    auto it_shader = declares.find(nuanceur);
    if (it_shader != declares.end() &&
        it_shader->second.find(nom_uniforme) != it_shader->second.end()) {
        ++compteurs.envois;
    }
}

Compteurs simuler_reglage(bool toujours_urang,
                          const std::vector<Dessin>& dessins,
                          const std::vector<int>& images_debug,
                          const std::unordered_map<std::string, std::unordered_set<std::string>>& declares) {
    Compteurs compteurs;
    std::unordered_map<std::string, std::unordered_set<std::string>> cache_emplacements;

    for (std::size_t img = 0; img < images_debug.size(); ++img) {
        bool urang_actif = toujours_urang || (images_debug[img] == 1);

        for (const Dessin& d : dessins) {
            for (const std::string& u : d.uniformes) {
                poser_uniforme(d.nuanceur, u, declares, cache_emplacements, compteurs);
            }
            if (urang_actif) {
                poser_uniforme(d.nuanceur, "uRang", declares, cache_emplacements, compteurs);
            }
        }
    }

    return compteurs;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long s;
    if (!(std::cin >> s)) {
        return 0;
    }

    std::unordered_map<std::string, std::unordered_set<std::string>> declares;
    for (long long i = 0; i < s; ++i) {
        std::string nom_nuanceur;
        long long k;
        std::cin >> nom_nuanceur >> k;
        std::unordered_set<std::string>& ensemble = declares[nom_nuanceur];
        for (long long j = 0; j < k; ++j) {
            std::string u;
            std::cin >> u;
            ensemble.insert(u);
        }
    }

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Dessin> dessins;
    dessins.reserve(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        Dessin d;
        long long m;
        std::cin >> d.nuanceur >> m;
        d.uniformes.reserve(static_cast<std::size_t>(m));
        for (long long j = 0; j < m; ++j) {
            std::string v;
            std::cin >> v;
            d.uniformes.push_back(v);
        }
        dessins.push_back(std::move(d));
    }

    long long f;
    if (!(std::cin >> f)) {
        return 0;
    }

    std::vector<int> images_debug(static_cast<std::size_t>(f), 0);
    for (long long i = 0; i < f; ++i) {
        std::cin >> images_debug[static_cast<std::size_t>(i)];
    }

    Compteurs toujours = simuler_reglage(true, dessins, images_debug, declares);
    Compteurs conditionnel = simuler_reglage(false, dessins, images_debug, declares);

    long long eco_recherches = toujours.recherches - conditionnel.recherches;
    long long eco_cache = toujours.cache - conditionnel.cache;
    long long eco_envois = toujours.envois - conditionnel.envois;

    std::cout << "TOUJOURS RECHERCHES " << toujours.recherches
              << " CACHE " << toujours.cache
              << " ENVOIS " << toujours.envois << std::endl;

    std::cout << "CONDITIONNEL RECHERCHES " << conditionnel.recherches
              << " CACHE " << conditionnel.cache
              << " ENVOIS " << conditionnel.envois << std::endl;

    std::cout << "ECONOMIE RECHERCHES " << eco_recherches
              << " CACHE " << eco_cache
              << " ENVOIS " << eco_envois << std::endl;

    return 0;
}