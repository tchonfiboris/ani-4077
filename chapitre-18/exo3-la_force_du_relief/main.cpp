#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

namespace {

constexpr double PI = 3.141592653589793238462643383279502884;
constexpr double DEG_TO_RAD = PI / 180.0;
constexpr double RAD_TO_DEG = 180.0 / PI;

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

double dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

Vec3 normalize(const Vec3& v) {
    const double len = std::sqrt(dot(v, v));
    if (len == 0.0) {
        return {0.0, 0.0, 0.0};
    }
    return {v.x / len, v.y / len, v.z / len};
}

double clean_zero(double val, double half_unit) {
    if (std::fabs(val) < half_unit) {
        return 0.0;
    }
    return val;
}

double round_decimals(double val, int decimals) {
    const double scale = std::pow(10.0, decimals);
    const double half_unit = 0.5 / scale;
    const double snapped = clean_zero(val, half_unit);
    const double rounded = std::round(snapped * scale) / scale;
    return clean_zero(rounded, half_unit);
}

} // namespace

int main() {
    Vec3 n_raw, t_raw, l_raw;
    int r = 0, g = 0, b = 0;
    double seuil_deg = 0.0;

    if (!(std::cin >> n_raw.x >> n_raw.y >> n_raw.z)) {
        return 0;
    }
    if (!(std::cin >> t_raw.x >> t_raw.y >> t_raw.z)) {
        return 0;
    }
    if (!(std::cin >> r >> g >> b)) {
        return 0;
    }
    if (!(std::cin >> l_raw.x >> l_raw.y >> l_raw.z)) {
        return 0;
    }
    if (!(std::cin >> seuil_deg)) {
        return 0;
    }

    int K = 0;
    if (!(std::cin >> K)) {
        return 0;
    }

    std::vector<double> forces(static_cast<size_t>(K));
    for (int i = 0; i < K; ++i) {
        std::cin >> forces[static_cast<size_t>(i)];
    }

    const Vec3 N = normalize(n_raw);
    const Vec3 t_orth_raw{
        t_raw.x - N.x * dot(N, t_raw),
        t_raw.y - N.y * dot(N, t_raw),
        t_raw.z - N.z * dot(N, t_raw)
    };
    const Vec3 T = normalize(t_orth_raw);
    const Vec3 B = cross(N, T);
    const Vec3 L = normalize(l_raw);

    const Vec3 m{
        2.0 * (static_cast<double>(r) / 255.0) - 1.0,
        2.0 * (static_cast<double>(g) / 255.0) - 1.0,
        2.0 * (static_cast<double>(b) / 255.0) - 1.0
    };

    for (double f : forces) {
        const Vec3 n_pert_raw{
            T.x * (f * m.x) + B.x * (f * m.y) + N.x * m.z,
            T.y * (f * m.x) + B.y * (f * m.y) + N.y * m.z,
            T.z * (f * m.x) + B.z * (f * m.y) + N.z * m.z
        };
        const Vec3 n_pert = normalize(n_pert_raw);

        double cos_angle = dot(n_pert, N);
        if (cos_angle < -1.0) {
            cos_angle = -1.0;
        } else if (cos_angle > 1.0) {
            cos_angle = 1.0;
        }

        const double angle_deg = std::acos(cos_angle) * RAD_TO_DEG;
        const double diffus = std::max(0.0, dot(n_pert, L));
        const char* etat = (angle_deg > seuil_deg) ? "EXCESSIF" : "CREDIBLE";

        const double f_out = round_decimals(f, 2);
        const double angle_out = round_decimals(angle_deg, 2);
        const double diffus_out = round_decimals(diffus, 3);

        std::printf("FORCE %.2f ANGLE %.2f DIFFUS %.3f %s\n",
                    f_out, angle_out, diffus_out, etat);
    }

    const double xy_mag = std::hypot(m.x, m.y);
    double limite = 0.0;
    if (xy_mag > 0.0) {
        const double tan_seuil = std::tan(seuil_deg * DEG_TO_RAD);
        limite = (tan_seuil * m.z) / xy_mag;
    }

    const double limite_out = round_decimals(limite, 3);
    std::printf("LIMITE %.3f\n", limite_out);

    return 0;
}
