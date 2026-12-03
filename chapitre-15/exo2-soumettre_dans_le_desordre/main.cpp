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
    int x0;
    int x1;
    long long couleur;
    int rang_entree;
};

int rang_espace(const std::string& espace) {
    return (espace == "MONDE") ? 0 : 1;
}

std::vector<long long> dessiner_rangee(int largeur, const std::vector<Objet>& objets, const std::vector<int>& ordre_soumission, bool tri_actif) {
    std::vector<int> ordre_emission = ordre_soumission;

    if (tri_actif) {
        std::stable_sort(ordre_emission.begin(), ordre_emission.end(), [&](int idx_a, int idx_b) {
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
    }

    std::vector<long long> pixels(static_cast<std::size_t>(largeur), 0);
    for (int idx : ordre_emission) {
        const Objet& obj = objets[idx];
        for (int x = obj.x0; x <= obj.x1; ++x) {
            pixels[static_cast<std::size_t>(x)] = obj.couleur;
        }
    }

    return pixels;
}

void afficher_rangee(const std::string& etiquette, const std::vector<long long>& pixels) {
    std::cout << etiquette;
    for (long long c : pixels) {
        std::cout << " " << c;
    }
    std::cout << std::endl;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int w, n;
    if (!(std::cin >> w >> n)) {
        return 0;
    }

    std::vector<Objet> objets(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture
                  >> objets[i].x0 >> objets[i].x1 >> objets[i].couleur;
        objets[i].rang_entree = i;
    }

    // Ordre DONNE : ordre de l'entrée
    std::vector<int> ordre_donne(static_cast<std::size_t>(n));
    std::iota(ordre_donne.begin(), ordre_donne.end(), 0);

    // Ordre AVANT : INTERFACE d'abord, puis MONDE, en conservant l'ordre relatif
    std::vector<int> ordre_avant;
    ordre_avant.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        if (objets[i].espace == "INTERFACE") {
            ordre_avant.push_back(i);
        }
    }
    for (int i = 0; i < n; ++i) {
        if (objets[i].espace != "INTERFACE") {
            ordre_avant.push_back(i);
        }
    }

    std::vector<long long> actif_donne = dessiner_rangee(w, objets, ordre_donne, true);
    std::vector<long long> actif_avant = dessiner_rangee(w, objets, ordre_avant, true);
    std::vector<long long> inactif_donne = dessiner_rangee(w, objets, ordre_donne, false);
    std::vector<long long> inactif_avant = dessiner_rangee(w, objets, ordre_avant, false);

    afficher_rangee("ACTIF DONNE", actif_donne);
    afficher_rangee("ACTIF AVANT", actif_avant);
    afficher_rangee("INACTIF DONNE", inactif_donne);
    afficher_rangee("INACTIF AVANT", inactif_avant);

    bool change_avec_tri = (actif_donne != actif_avant);
    bool change_sans_tri = (inactif_donne != inactif_avant);

    std::cout << "CHANGE AVEC TRI " << (change_avec_tri ? "OUI" : "NON") << std::endl;
    std::cout << "CHANGE SANS TRI " << (change_sans_tri ? "OUI" : "NON") << std::endl;

    // Pour INACTIF AVANT, l'ordre de dessin est directement ordre_avant.
    // On suit le dernier espace dessiné ("MONDE" ou "INTERFACE") sur chaque colonne.
    std::vector<std::string> dernier_espace(static_cast<std::size_t>(w), "");
    for (int idx : ordre_avant) {
        const Objet& obj = objets[idx];
        for (int x = obj.x0; x <= obj.x1; ++x) {
            dernier_espace[static_cast<std::size_t>(x)] = obj.espace;
        }
    }

    int interface_cachee = 0;
    for (int x = 0; x < w; ++x) {
        bool couvert_interface = false;
        for (int i = 0; i < n; ++i) {
            if (objets[i].espace == "INTERFACE" && objets[i].x0 <= x && x <= objets[i].x1) {
                couvert_interface = true;
                break;
            }
        }
        if (couvert_interface && dernier_espace[static_cast<std::size_t>(x)] == "MONDE") {
            ++interface_cachee;
        }
    }

    std::cout << "INTERFACE CACHEE " << interface_cachee << std::endl;

    return 0;
}