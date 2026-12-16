#include <iostream>
#include <string>
#include <vector>

namespace {

struct TextureEntry {
    std::string name;
    std::string usage;
};

long long compute_exact_bytes(long long w, long long h, int mipmaps) {
    long long cur_w = w;
    long long cur_h = h;
    long long total = cur_w * cur_h * 4LL;

    if (mipmaps == 1) {
        while (cur_w > 1LL || cur_h > 1LL) {
            cur_w = (cur_w > 1LL) ? (cur_w / 2LL) : 1LL;
            cur_h = (cur_h > 1LL) ? (cur_h / 2LL) : 1LL;
            total += cur_w * cur_h * 4LL;
        }
    }

    return total;
}

long long compute_estimated_bytes(long long w, long long h, int mipmaps) {
    const long long base = w * h * 4LL;
    if (mipmaps == 1) {
        return base + (base / 3LL);
    }
    return base;
}

} // namespace

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    std::vector<TextureEntry> library;
    library.reserve(static_cast<size_t>(N));

    long long poses = 0;
    long long couleurs = 0;
    long long donnees = 0;
    long long reemploi = 0;
    long long conflits = 0;
    long long total_octets = 0;
    long long total_estime = 0;

    for (int k = 1; k <= N; ++k) {
        std::string name;
        std::string usage;
        long long w = 0;
        long long h = 0;
        int mipmaps = 0;

        std::cin >> name >> usage >> w >> h >> mipmaps;

        const TextureEntry* existing = nullptr;
        for (const TextureEntry& entry : library) {
            if (entry.name == name) {
                existing = &entry;
                break;
            }
        }

        if (existing != nullptr) {
            if (existing->usage == usage) {
                ++reemploi;
                std::cout << k << " REEMPLOI " << name << "\n";
            } else {
                ++conflits;
                std::cout << k << " CONFLIT " << name << " DEJA " << existing->usage << "\n";
            }
            continue;
        }

        const std::string space = (usage == "COULEUR") ? "SRGB" : "LINEAIRE";
        const long long exact_bytes = compute_exact_bytes(w, h, mipmaps);
        const long long est_bytes = compute_estimated_bytes(w, h, mipmaps);

        library.push_back(TextureEntry{name, usage});
        ++poses;
        if (usage == "COULEUR") {
            ++couleurs;
        } else {
            ++donnees;
        }
        total_octets += exact_bytes;
        total_estime += est_bytes;

        std::cout << k << " NOUVELLE " << name << " " << space << " " << exact_bytes << "\n";
    }

    std::cout << "POSEES " << poses
              << " COULEURS " << couleurs
              << " DONNEES " << donnees
              << " REEMPLOIS " << reemploi
              << " CONFLITS " << conflits << "\n";

    std::cout << "OCTETS " << total_octets
              << " ESTIME " << total_estime << "\n";

    return 0;
}
