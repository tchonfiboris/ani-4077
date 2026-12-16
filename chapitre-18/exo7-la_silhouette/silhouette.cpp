#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>

namespace {

double clean_zero(double val, int decimals) {
    const double scale = std::pow(10.0, decimals);
    const double half_unit = 0.5 / scale;
    if (std::fabs(val) < half_unit) {
        return 0.0;
    }
    const double rounded = std::round(val * scale) / scale;
    if (std::fabs(rounded) < half_unit) {
        return 0.0;
    }
    return rounded;
}

} // namespace

int main() {
    double R = 0.0, h = 0.0;
    double a = 0.0, f = 0.0;
    double lx = 0.0, lz = 0.0;
    double x0 = 0.0, pas = 0.0;
    int n = 0;

    if (!(std::cin >> R >> h)) {
        return 0;
    }
    if (!(std::cin >> a >> f)) {
        return 0;
    }
    if (!(std::cin >> lx >> lz)) {
        return 0;
    }
    if (!(std::cin >> x0 >> pas >> n)) {
        return 0;
    }

    const double l_len = std::hypot(lx, lz);
    const double nlx = (l_len > 0.0) ? (lx / l_len) : 0.0;
    const double nlz = (l_len > 0.0) ? (lz / l_len) : 0.0;

    int c1 = 0;
    int c2 = 0;
    int c3 = 0;
    double max_diff = 0.0;

    for (int i = 0; i < n; ++i) {
        const double x = x0 + static_cast<double>(i) * pas;
        const double abs_x = std::fabs(x);
        const double x_out = clean_zero(x, 2);

        if (abs_x <= R) {
            double nx = 0.0;
            double nz = 1.0;
            if (R > 0.0) {
                nx = x / R;
                const double inside = std::max(0.0, 1.0 - nx * nx);
                nz = std::sqrt(inside);
            }

            // Tangente dans le plan du profil : T = (N.z, -N.x)
            const double tx = nz;
            const double tz = -nx;

            const double b = a * std::sin(f * x);

            // Normale perturbée : T * b + N, normalisée
            const double px_raw = tx * b + nx;
            const double pz_raw = tz * b + nz;
            const double p_len = std::hypot(px_raw, pz_raw);
            const double npx = (p_len > 0.0) ? (px_raw / p_len) : nx;
            const double npz = (p_len > 0.0) ? (pz_raw / p_len) : nz;

            const double sans = std::max(0.0, nx * nlx + nz * nlz);
            const double relief = std::max(0.0, npx * nlx + npz * nlz);

            const double diff = std::fabs(sans - relief);
            if (diff > max_diff) {
                max_diff = diff;
            }

            ++c1;
            ++c2;
            ++c3;

            std::printf("%.2f %.3f %.3f\n",
                        x_out,
                        clean_zero(sans, 3),
                        clean_zero(relief, 3));
        } else if (abs_x <= R + h) {
            ++c3;
            std::printf("%.2f BORD\n", x_out);
        } else {
            std::printf("%.2f VIDE\n", x_out);
        }
    }

    std::printf("CONTOUR %d %d %d\n", c1, c2, c3);
    std::printf("ECART %.3f\n", clean_zero(max_diff, 3));

    return 0;
}
