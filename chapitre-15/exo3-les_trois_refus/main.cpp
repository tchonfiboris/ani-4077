#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long k;
    if (!(std::cin >> k)) {
        return 0;
    }

    std::string etat = "REPOS";
    long long soumis = 0;
    long long dessines = 0;
    long long refuses = 0;
    long long refus_total = 0;
    long long num_image = 1;
    std::vector<std::string> file_attente;

    auto refuser = [&]() {
        ++refuses;
        ++refus_total;
    };

    auto finir_image = [&]() {
        long long perdus = soumis - dessines;
        std::cout << "IMAGE " << num_image
                  << " SOUMIS " << soumis
                  << " DESSINES " << dessines
                  << " REFUSES " << refuses
                  << " PERDUS " << perdus << std::endl;
        ++num_image;
        etat = "REPOS";
    };

    for (long long i = 0; i < k; ++i) {
        std::string appel;
        std::cin >> appel;

        if (appel == "NOUVELLE") {
            if (etat != "REPOS") {
                finir_image();
            }
            soumis = 0;
            dessines = 0;
            refuses = 0;
            file_attente.clear();
            etat = "IMAGE";
        } else if (appel == "SCENE") {
            if (etat != "IMAGE") {
                refuser();
            } else {
                etat = "SCENE";
            }
        } else if (appel == "SOUMETTRE") {
            std::string nom, poignee;
            std::cin >> nom >> poignee;
            if (etat != "SCENE" || poignee == "NULLE") {
                refuser();
            } else {
                file_attente.push_back(nom);
                ++soumis;
            }
        } else if (appel == "VIDER") {
            if (etat != "SCENE") {
                refuser();
            } else {
                dessines += static_cast<long long>(file_attente.size());
                file_attente.clear();
            }
        } else if (appel == "FINIR") {
            if (etat == "REPOS") {
                refuser();
            } else {
                finir_image();
            }
        }
    }

    std::cout << "RAPPORT SOUMIS " << soumis
              << " DESSINES " << dessines
              << " REFUSES " << refuses << std::endl;
    std::cout << "ETAT " << etat << std::endl;
    std::cout << "REFUS TOTAL " << refus_total << std::endl;

    return 0;
}