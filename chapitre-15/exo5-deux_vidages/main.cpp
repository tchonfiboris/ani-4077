#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct Objet {
    std::string nom;
    std::string espace;
    long long nuanceur;
    long long texture;
};

struct CacheLiaisons {
    long long prog = 0;
    long long tex = 0;
    long long vao = 0;
};

int rang_espace(const std::string& espace) {
    return (espace == "MONDE") ? 0 : 1;
}

void trier_stable(std::vector<Objet>& objets) {
    std::stable_sort(objets.begin(), objets.end(), [](const Objet& a, const Objet& b) {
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
}

long long dessiner_liste(const std::vector<Objet>& objets_tries, CacheLiaisons& cache,
                         bool& interface_vue, long long& interface_avant_monde) {
    long long emises = 0;
    const long long vao_requis = 1;

    for (const Objet& obj : objets_tries) {
        if (obj.espace == "INTERFACE") {
            interface_vue = true;
        } else if (interface_vue && obj.espace == "MONDE") {
            ++interface_avant_monde;
        }

        if (obj.nuanceur != cache.prog) {
            cache.prog = obj.nuanceur;
            ++emises;
        }
        if (obj.texture != cache.tex) {
            cache.tex = obj.texture;
            ++emises;
        }
        if (vao_requis != cache.vao) {
            cache.vao = vao_requis;
            ++emises;
        }
    }

    return emises;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long k;
    if (!(std::cin >> k)) {
        return 0;
    }

    std::vector<Objet> file_courante;
    std::vector<Objet> tous_soumis;
    CacheLiaisons cache_image;

    long long num_vidage = 0;
    long long total_emises = 0;
    bool interface_vue = false;
    long long interface_avant_monde = 0;

    for (long long i = 0; i < k; ++i) {
        std::string appel;
        std::cin >> appel;

        if (appel == "SOUMETTRE") {
            Objet obj;
            std::cin >> obj.nom >> obj.espace >> obj.nuanceur >> obj.texture;
            file_courante.push_back(obj);
            tous_soumis.push_back(obj);
        } else if (appel == "VIDER") {
            ++num_vidage;
            trier_stable(file_courante);

            std::cout << "VIDAGE " << num_vidage;
            if (file_courante.empty()) {
                std::cout << " AUCUN";
            } else {
                for (const Objet& obj : file_courante) {
                    std::cout << " " << obj.nom;
                }
            }
            std::cout << std::endl;

            total_emises += dessiner_liste(file_courante, cache_image, interface_vue, interface_avant_monde);
            file_courante.clear();
        }
    }

    // Calcul sur un vidage unique de tous les objets soumis, avec un cache neuf
    std::vector<Objet> seul_vidage = tous_soumis;
    trier_stable(seul_vidage);
    CacheLiaisons cache_neuf;
    bool dummy_interface = false;
    long long dummy_iam = 0;
    long long seul_vidage_emises = dessiner_liste(seul_vidage, cache_neuf, dummy_interface, dummy_iam);

    long long oublies = static_cast<long long>(file_courante.size());

    std::cout << "EMISES " << total_emises << std::endl;
    std::cout << "UN SEUL VIDAGE EMISES " << seul_vidage_emises << std::endl;
    std::cout << "OUBLIES " << oublies << std::endl;
    std::cout << "INTERFACE AVANT MONDE " << interface_avant_monde << std::endl;

    return 0;
}