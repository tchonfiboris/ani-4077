#include <cmath>
#include <iostream>
#include <vector>

namespace {

constexpr double EPS = 1e-8;
constexpr double PI = 3.14159265358979323846;
constexpr double RAD_TO_DEG = 180.0 / PI;

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

long long round_floor_05(double val) {
    return static_cast<long long>(std::floor(val + 0.5));
}

long long to_milli(double c) {
    return round_floor_05(c * 1000.0);
}

double norm_length(const Vec3& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3 normalize_or_default_up(const Vec3& v) {
    const double len = norm_length(v);
    if (len <= EPS) {
        return {0.0, 1.0, 0.0};
    }
    return {v.x / len, v.y / len, v.z / len};
}

Vec3 normalize_nonzero(const Vec3& v) {
    const double len = norm_length(v);
    if (len <= 0.0) {
        return {0.0, 0.0, 0.0};
    }
    return {v.x / len, v.y / len, v.z / len};
}

double angle_deg_between_unit(const Vec3& a, const Vec3& b) {
    double dot = a.x * b.x + a.y * b.y + a.z * b.z;
    if (dot < -1.0) {
        dot = -1.0;
    } else if (dot > 1.0) {
        dot = 1.0;
    }
    return std::acos(dot) * RAD_TO_DEG;
}

} // namespace

int main() {
    int V;
    if (!(std::cin >> V)) {
        return 0;
    }

    if (V == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Vec3> positions(static_cast<size_t>(V));
    for (int i = 0; i < V; ++i) {
        long long x, y, z;
        std::cin >> x >> y >> z;
        positions[static_cast<size_t>(i)] = {
            static_cast<double>(x),
            static_cast<double>(y),
            static_cast<double>(z)
        };
    }

    int T;
    if (!(std::cin >> T)) {
        return 0;
    }

    std::vector<Vec3> weighted_acc(static_cast<size_t>(V), {0.0, 0.0, 0.0});
    std::vector<Vec3> naive_acc(static_cast<size_t>(V), {0.0, 0.0, 0.0});

    for (int t = 0; t < T; ++t) {
        int a, b, c;
        std::cin >> a >> b >> c;

        const Vec3& pa = positions[static_cast<size_t>(a)];
        const Vec3& pb = positions[static_cast<size_t>(b)];
        const Vec3& pc = positions[static_cast<size_t>(c)];

        const double ux = pb.x - pa.x;
        const double uy = pb.y - pa.y;
        const double uz = pb.z - pa.z;

        const double vx = pc.x - pa.x;
        const double vy = pc.y - pa.y;
        const double vz = pc.z - pa.z;

        const Vec3 cross{
            uy * vz - uz * vy,
            uz * vx - ux * vz,
            ux * vy - uy * vx
        };

        // Pondérée : accumulation directe du produit vectoriel (proportionnel à 2 * aire)
        for (int idx : {a, b, c}) {
            weighted_acc[static_cast<size_t>(idx)].x += cross.x;
            weighted_acc[static_cast<size_t>(idx)].y += cross.y;
            weighted_acc[static_cast<size_t>(idx)].z += cross.z;
        }

        // Naïve : normalisation de la face avant accumulation
        const double face_len = norm_length(cross);
        if (face_len > EPS) {
            const Vec3 unit_face{
                cross.x / face_len,
                cross.y / face_len,
                cross.z / face_len
            };
            for (int idx : {a, b, c}) {
                naive_acc[static_cast<size_t>(idx)].x += unit_face.x;
                naive_acc[static_cast<size_t>(idx)].y += unit_face.y;
                naive_acc[static_cast<size_t>(idx)].z += unit_face.z;
            }
        }
    }

    int F;
    if (!(std::cin >> F)) {
        return 0;
    }

    std::vector<Vec3> file_normals(static_cast<size_t>(F));
    for (int i = 0; i < F; ++i) {
        long long nx, ny, nz;
        std::cin >> nx >> ny >> nz;
        file_normals[static_cast<size_t>(i)] = normalize_nonzero({
            static_cast<double>(nx),
            static_cast<double>(ny),
            static_cast<double>(nz)
        });
    }

    std::vector<Vec3> unit_weighted(static_cast<size_t>(V));
    std::vector<Vec3> unit_naive(static_cast<size_t>(V));

    double max_between_deg = 0.0;
    double max_file_weighted_deg = 0.0;
    double max_file_naive_deg = 0.0;

    for (int i = 0; i < V; ++i) {
        const Vec3 uw = normalize_or_default_up(weighted_acc[static_cast<size_t>(i)]);
        const Vec3 un = normalize_or_default_up(naive_acc[static_cast<size_t>(i)]);

        unit_weighted[static_cast<size_t>(i)] = uw;
        unit_naive[static_cast<size_t>(i)] = un;

        const double ang_between = angle_deg_between_unit(uw, un);
        if (ang_between > max_between_deg) {
            max_between_deg = ang_between;
        }

        if (F == V) {
            const Vec3& uf = file_normals[static_cast<size_t>(i)];
            const double ang_w = angle_deg_between_unit(uw, uf);
            const double ang_n = angle_deg_between_unit(un, uf);
            if (ang_w > max_file_weighted_deg) {
                max_file_weighted_deg = ang_w;
            }
            if (ang_n > max_file_naive_deg) {
                max_file_naive_deg = ang_n;
            }
        }

        std::cout << i
                  << " PONDEREE " << to_milli(uw.x) << " " << to_milli(uw.y) << " " << to_milli(uw.z)
                  << " NAIVE " << to_milli(un.x) << " " << to_milli(un.y) << " " << to_milli(un.z)
                  << "\n";
    }

    std::cout << "ECART ENTRE LES DEUX " << round_floor_05(max_between_deg) << "\n";

    if (F == 0) {
        std::cout << "FICHIER AUCUNE\n";
    } else {
        std::cout << "ECART AU FICHIER PONDEREE " << round_floor_05(max_file_weighted_deg)
                  << " NAIVE " << round_floor_05(max_file_naive_deg) << "\n";
    }

    return 0;
}
