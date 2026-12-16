#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

namespace {

double read_as_data(int o) {
    return static_cast<double>(o) / 255.0;
}

double read_as_color(int o) {
    const double c = static_cast<double>(o) / 255.0;
    if (c <= 0.04045) {
        return c / 12.92;
    }
    return std::pow((c + 0.055) / 1.055, 2.4);
}

double read_by_usage(const std::string& usage, int o) {
    if (usage == "COULEUR") {
        return read_as_color(o);
    }
    return read_as_data(o);
}

double normalize_zero(double val) {
    if (std::fabs(val) < 0.0005) {
        return 0.0;
    }
    return val;
}

double round_milli(double val) {
    const double r = std::round(val * 1000.0) / 1000.0;
    return normalize_zero(r);
}

std::string classify_state(const std::string& nature,
                           const std::string& declare,
                           int o,
                           double juste,
                           double lu) {
    if (declare == nature) {
        return "BON";
    }
    if (o == 0 || o == 255) {
        return "INVISIBLE";
    }
    if (lu < juste) {
        return "PLUS-SOMBRE";
    }
    return "PLUS-CLAIR";
}

} // namespace

int main() {
    int N = 0;
    if (!(std::cin >> N)) {
        return 0;
    }

    long long fautes = 0;
    int pire_index = 0;
    double pire_abs_diff = 0.0;

    for (int k = 1; k <= N; ++k) {
        std::string nature;
        std::string declare;
        int o = 0;
        std::cin >> nature >> declare >> o;

        const double juste_raw = read_by_usage(nature, o);
        const double lu_raw = read_by_usage(declare, o);
        const double ecart_raw = lu_raw - juste_raw;

        const double juste_disp = round_milli(juste_raw);
        const double lu_disp = round_milli(lu_raw);
        const double ecart_disp = round_milli(ecart_raw);

        const std::string etat = classify_state(nature, declare, o, juste_raw, lu_raw);

        std::printf("%d JUSTE %.3f LU %.3f ECART %.3f %s\n",
                    k, juste_disp, lu_disp, ecart_disp, etat.c_str());

        if (nature == "DONNEE") {
            const double comp_a = round_milli(2.0 * juste_raw - 1.0);
            const double comp_b = round_milli(2.0 * lu_raw - 1.0);
            std::printf("%d COMPOSANTE %.3f %.3f\n", k, comp_a, comp_b);
        }

        if (declare != nature) {
            ++fautes;
            const double abs_ecart = std::fabs(ecart_raw);
            if (abs_ecart > pire_abs_diff) {
                pire_abs_diff = abs_ecart;
                pire_index = k;
            }
        }
    }

    std::cout << "FAUTES " << fautes << "\n";
    if (pire_index == 0 || std::fabs(pire_abs_diff) < 0.0005) {
        std::cout << "PIRE AUCUN\n";
    } else {
        std::cout << "PIRE " << pire_index << "\n";
    }

    return 0;
}
