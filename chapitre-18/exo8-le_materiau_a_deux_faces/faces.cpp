#include <iostream>
#include <string>
#include <vector>

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    struct TriangleItem {
        int index = 0;
        std::string mat;
        long long area2 = 0;
    };

    std::vector<TriangleItem> items;
    items.reserve(static_cast<size_t>(N));

    long long dessines = 0;
    long long elimines = 0;
    long long retournes = 0;

    for (int k = 1; k <= N; ++k) {
        std::string mat;
        long long x1, y1, x2, y2, x3, y3;
        std::cin >> mat >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

        const long long area2 = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
        items.push_back(TriangleItem{k, mat, area2});

        if (area2 > 0) {
            std::cout << k << " FACE DESSINE\n";
            ++dessines;
        } else if (area2 == 0) {
            std::cout << k << " NUL IGNORE\n";
        } else {
            if (mat == "UNE") {
                std::cout << k << " DOS ELIMINE\n";
                ++elimines;
            } else {
                std::cout << k << " DOS RETOURNE\n";
                ++dessines;
                ++retournes;
            }
        }
    }

    std::cout << "DESSINES " << dessines
              << " ELIMINES " << elimines
              << " RETOURNES " << retournes << "\n";

    auto eval_order = [](const std::vector<std::string>& seq, long long& passes, long long& bascules) {
        passes = 0;
        bascules = 0;
        std::string current_state = "UNE";
        std::string prev_mat;
        bool has_prev = false;

        for (const std::string& m : seq) {
            if (!has_prev || m != prev_mat) {
                ++passes;
                prev_mat = m;
                has_prev = true;
            }
            if (m != current_state) {
                ++bascules;
                current_state = m;
            }
        }
    };

    std::vector<std::string> given_non_null;
    std::vector<std::string> sorted_non_null;

    for (const auto& it : items) {
        if (it.area2 != 0) {
            given_non_null.push_back(it.mat);
            if (it.mat == "UNE") {
                sorted_non_null.push_back(it.mat);
            }
        }
    }
    for (const auto& it : items) {
        if (it.area2 != 0 && it.mat != "UNE") {
            sorted_non_null.push_back(it.mat);
        }
    }

    long long donne_passes = 0, donne_bascules = 0;
    long long trie_passes = 0, trie_bascules = 0;
    eval_order(given_non_null, donne_passes, donne_bascules);
    eval_order(sorted_non_null, trie_passes, trie_bascules);

    std::cout << "DONNE PASSES " << donne_passes << " BASCULES " << donne_bascules << "\n";
    std::cout << "TRIE PASSES " << trie_passes << " BASCULES " << trie_bascules << "\n";

    return 0;
}
