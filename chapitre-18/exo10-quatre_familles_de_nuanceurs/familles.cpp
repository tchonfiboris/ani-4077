#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Material {
    std::string name;
    long long shader = 0;
    long long color_tex = 0;
};

struct DrawItem {
    size_t seq = 0;
    int space_rank = 0; // 0 = MONDE, 1 = INTERFACE
    long long mat_id = 0;
    long long shader = 0;
    long long color_tex = 0;
};

struct ChangeCounts {
    long long materials = 0;
    long long shaders = 0;
    long long textures = 0;
};

ChangeCounts count_changes(const std::vector<DrawItem>& ordered) {
    ChangeCounts res{};
    if (ordered.empty()) {
        return res;
    }

    res.materials = 1;
    res.shaders = 1;
    res.textures = 1;

    for (size_t i = 1; i < ordered.size(); ++i) {
        if (ordered[i].mat_id != ordered[i - 1].mat_id) {
            ++res.materials;
        }
        if (ordered[i].shader != ordered[i - 1].shader) {
            ++res.shaders;
        }
        if (ordered[i].color_tex != ordered[i - 1].color_tex) {
            ++res.textures;
        }
    }

    return res;
}

void print_order_line(const std::string& label, const ChangeCounts& c) {
    std::cout << label
              << " MATERIAUX " << c.materials
              << " NUANCEURS " << c.shaders
              << " TEXTURES " << c.textures << "\n";
}

} // namespace

int main() {
    long long M = 0;
    if (!(std::cin >> M) || M < 0) {
        return 0;
    }

    std::vector<Material> materials(static_cast<size_t>(M));
    for (long long i = 0; i < M; ++i) {
        std::cin >> materials[static_cast<size_t>(i)].name
                 >> materials[static_cast<size_t>(i)].shader
                 >> materials[static_cast<size_t>(i)].color_tex;
    }

    long long O = 0;
    if (!(std::cin >> O) || O < 0) {
        return 0;
    }

    std::vector<DrawItem> valid_items;
    valid_items.reserve(static_cast<size_t>(O));
    long long refused = 0;

    for (long long i = 0; i < O; ++i) {
        std::string space;
        long long mat_id = 0;
        std::cin >> space >> mat_id;

        if (mat_id < 0 || mat_id >= M) {
            ++refused;
            continue;
        }

        const Material& mat = materials[static_cast<size_t>(mat_id)];
        const int rank = (space == "MONDE") ? 0 : 1;

        valid_items.push_back(DrawItem{
            valid_items.size(),
            rank,
            mat_id,
            mat.shader,
            mat.color_tex
        });
    }

    std::vector<DrawItem> by_unsorted = valid_items;

    std::vector<DrawItem> by_material = valid_items;
    std::stable_sort(by_material.begin(), by_material.end(),
                     [](const DrawItem& a, const DrawItem& b) {
                         if (a.space_rank != b.space_rank) {
                             return a.space_rank < b.space_rank;
                         }
                         return a.mat_id < b.mat_id;
                     });

    std::vector<DrawItem> by_shader = valid_items;
    std::stable_sort(by_shader.begin(), by_shader.end(),
                     [](const DrawItem& a, const DrawItem& b) {
                         if (a.space_rank != b.space_rank) {
                             return a.space_rank < b.space_rank;
                         }
                         if (a.shader != b.shader) {
                             return a.shader < b.shader;
                         }
                         return a.mat_id < b.mat_id;
                     });

    std::cout << "REFUSES " << refused << "\n";
    print_order_line("SANS-TRI", count_changes(by_unsorted));
    print_order_line("MATERIAU", count_changes(by_material));
    print_order_line("NUANCEUR", count_changes(by_shader));

    return 0;
}
