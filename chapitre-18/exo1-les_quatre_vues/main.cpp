#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace {

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct ColorRGB {
    int r = 0;
    int g = 0;
    int b = 0;

    bool operator==(const ColorRGB& other) const {
        return r == other.r && g == other.g && b == other.b;
    }

    bool operator!=(const ColorRGB& other) const {
        return !(*this == other);
    }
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

double clamp01(double x) {
    if (x < 0.0) {
        return 0.0;
    }
    if (x > 1.0) {
        return 1.0;
    }
    return x;
}

double byte_to_data(int byte_val) {
    return static_cast<double>(byte_val) / 255.0;
}

double byte_to_srgb_linear(int byte_val) {
    const double c = static_cast<double>(byte_val) / 255.0;
    if (c <= 0.04045) {
        return c / 12.92;
    }
    return std::pow((c + 0.055) / 1.055, 2.4);
}

int to_byte_rounded(double c) {
    const double clamped = clamp01(c);
    return static_cast<int>(std::llround(255.0 * clamped));
}

ColorRGB encode_rgb(const Vec3& v) {
    return {
        to_byte_rounded(v.x),
        to_byte_rounded(v.y),
        to_byte_rounded(v.z)
    };
}

Vec3 perturb_normal(const Vec3& N, const Vec3& T, const Vec3& B,
                    const Vec3& map_rgb, double force) {
    const double mx = (2.0 * map_rgb.x - 1.0) * force;
    const double my = (2.0 * map_rgb.y - 1.0) * force;
    const double mz = 2.0 * map_rgb.z - 1.0;

    const Vec3 raw{
        T.x * mx + B.x * my + N.x * mz,
        T.y * mx + B.y * my + N.y * mz,
        T.z * mx + B.z * my + N.z * mz
    };
    return normalize(raw);
}

ColorRGB shade_lit(const Vec3& n, const Vec3& L, const Vec3& albedo_lin, const Vec3& tint) {
    const double d = std::max(0.0, dot(n, L));
    const double light_factor = 0.28 + 0.72 * d;

    const Vec3 linear_out{
        albedo_lin.x * tint.x * light_factor,
        albedo_lin.y * tint.y * light_factor,
        albedo_lin.z * tint.z * light_factor
    };
    return encode_rgb(linear_out);
}

} // namespace

int main() {
    Vec3 L_raw, N_raw, T_raw;
    double force = 0.0;
    Vec3 tint{1.0, 1.0, 1.0};

    if (!(std::cin >> L_raw.x >> L_raw.y >> L_raw.z)) {
        return 0;
    }
    if (!(std::cin >> N_raw.x >> N_raw.y >> N_raw.z)) {
        return 0;
    }
    if (!(std::cin >> T_raw.x >> T_raw.y >> T_raw.z)) {
        return 0;
    }
    if (!(std::cin >> force)) {
        return 0;
    }
    if (!(std::cin >> tint.x >> tint.y >> tint.z)) {
        return 0;
    }

    int P = 0;
    if (!(std::cin >> P)) {
        return 0;
    }

    const Vec3 L = normalize(L_raw);
    const Vec3 N = normalize(N_raw);
    const double nt = dot(N, T_raw);
    const Vec3 T_orth{
        T_raw.x - N.x * nt,
        T_raw.y - N.y * nt,
        T_raw.z - N.z * nt
    };
    const Vec3 T = normalize(T_orth);
    const Vec3 B = cross(N, T);

    long long diff_sans_relief = 0;
    long long diff_relief = 0;
    long long diff_srgb_faux = 0;

    for (int k = 1; k <= P; ++k) {
        int ar, ag, ab, hr, hg, hb;
        std::cin >> ar >> ag >> ab >> hr >> hg >> hb;

        const Vec3 albedo_lin{
            byte_to_srgb_linear(ar),
            byte_to_srgb_linear(ag),
            byte_to_srgb_linear(ab)
        };

        const Vec3 h_data{
            byte_to_data(hr),
            byte_to_data(hg),
            byte_to_data(hb)
        };

        const Vec3 h_srgb{
            byte_to_srgb_linear(hr),
            byte_to_srgb_linear(hg),
            byte_to_srgb_linear(hb)
        };

        const Vec3 n_complet = perturb_normal(N, T, B, h_data, force);
        const ColorRGB col_complet = shade_lit(n_complet, L, albedo_lin, tint);

        const ColorRGB col_sans_relief = shade_lit(N, L, albedo_lin, tint);

        const Vec3 relief_01{
            n_complet.x * 0.5 + 0.5,
            n_complet.y * 0.5 + 0.5,
            n_complet.z * 0.5 + 0.5
        };
        const ColorRGB col_relief = encode_rgb(relief_01);

        const Vec3 n_srgb_faux = perturb_normal(N, T, B, h_srgb, force);
        const ColorRGB col_srgb_faux = shade_lit(n_srgb_faux, L, albedo_lin, tint);

        std::cout << k << " COMPLET " << col_complet.r << " " << col_complet.g << " " << col_complet.b << "\n";
        std::cout << k << " SANS-RELIEF " << col_sans_relief.r << " " << col_sans_relief.g << " " << col_sans_relief.b << "\n";
        std::cout << k << " RELIEF " << col_relief.r << " " << col_relief.g << " " << col_relief.b << "\n";
        std::cout << k << " SRGB-FAUX " << col_srgb_faux.r << " " << col_srgb_faux.g << " " << col_srgb_faux.b << "\n";

        if (col_sans_relief != col_complet) {
            ++diff_sans_relief;
        }
        if (col_relief != col_complet) {
            ++diff_relief;
        }
        if (col_srgb_faux != col_complet) {
            ++diff_srgb_faux;
        }
    }

    std::cout << "DIFFERENCES SANS-RELIEF " << diff_sans_relief
              << " RELIEF " << diff_relief
              << " SRGB-FAUX " << diff_srgb_faux << "\n";

    return 0;
}
