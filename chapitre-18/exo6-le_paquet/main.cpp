#include <iostream>
#include <string>

int main() {
    long long width = 0LL;
    long long height = 0LL;
    long long limit = 0LL;
    long long extra = 0LL;

    if (!(std::cin >> width >> height >> limit >> extra)) {
        return 0;
    }

    int N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    const long long bytes_per_image = width * height * 4LL;

    long long total_savings_bytes = 0LL;
    long long saved_materials = 0LL;

    for (int i = 0; i < N; ++i) {
        std::string name;
        long long c = 0LL;
        long long v = 0LL;
        long long g = 0LL;

        std::cin >> name >> c >> v >> g;

        const long long images_before = c + v + g;
        const long long u_before = images_before + extra;
        const long long o_before = images_before * bytes_per_image;
        const bool before_fits = (u_before <= limit);
        const char* state_before = before_fits ? "TIENT" : "DEBORDE";

        const long long packed_gray_images = (g > 0LL) ? ((g + 2LL) / 3LL) : 0LL;
        const long long images_after = c + v + packed_gray_images;
        const long long u_after = images_after + extra;
        const long long o_after = images_after * bytes_per_image;
        const bool after_fits = (u_after <= limit);
        const char* state_after = after_fits ? "TIENT" : "DEBORDE";

        total_savings_bytes += (o_before - o_after);
        if (!before_fits && after_fits) {
            ++saved_materials;
        }

        std::cout << name
                  << " AVANT " << u_before << " " << o_before << " " << state_before
                  << " PAQUET " << u_after << " " << o_after << " " << state_after << "\n";
    }

    std::cout << "ECONOMIE " << total_savings_bytes << "\n";
    std::cout << "SAUVES " << saved_materials << "\n";

    return 0;
}
