#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double DEG_TO_RAD = PI / 180.0;

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

struct AABB {
    Vec3 min_pt{};
    Vec3 max_pt{};
};

AABB compute_aabb(const std::vector<Vec3>& pts) {
    AABB box{pts[0], pts[0]};
    for (size_t i = 1; i < pts.size(); ++i) {
        box.min_pt.x = std::min(box.min_pt.x, pts[i].x);
        box.min_pt.y = std::min(box.min_pt.y, pts[i].y);
        box.min_pt.z = std::min(box.min_pt.z, pts[i].z);

        box.max_pt.x = std::max(box.max_pt.x, pts[i].x);
        box.max_pt.y = std::max(box.max_pt.y, pts[i].y);
        box.max_pt.z = std::max(box.max_pt.z, pts[i].z);
    }
    return box;
}

Vec3 rotate_y(const Vec3& p, double cos_a, double sin_a) {
    return {
        p.x * cos_a + p.z * sin_a,
        p.y,
        -p.x * sin_a + p.z * cos_a
    };
}

} // namespace

int main() {
    int N;
    if (!(std::cin >> N) || N < 1) {
        return 0;
    }

    std::vector<Vec3> points(static_cast<size_t>(N));
    for (int i = 0; i < N; ++i) {
        std::cin >> points[static_cast<size_t>(i)].x
                 >> points[static_cast<size_t>(i)].y
                 >> points[static_cast<size_t>(i)].z;
    }

    double S;
    int K;
    if (!(std::cin >> S >> K)) {
        return 0;
    }

    std::vector<long long> angles(static_cast<size_t>(K));
    for (int i = 0; i < K; ++i) {
        std::cin >> angles[static_cast<size_t>(i)];
    }

    const AABB init_box = compute_aabb(points);

    const Vec3 center{
        0.5 * (init_box.min_pt.x + init_box.max_pt.x),
        0.5 * (init_box.min_pt.y + init_box.max_pt.y),
        0.5 * (init_box.min_pt.z + init_box.max_pt.z)
    };

    const double dx = init_box.max_pt.x - init_box.min_pt.x;
    const double dy = init_box.max_pt.y - init_box.min_pt.y;
    const double dz = init_box.max_pt.z - init_box.min_pt.z;
    const double max_side = std::max({dx, dy, dz});
    const double denom = (max_side == 0.0) ? 1.0 : max_side;
    const double scale = S / denom;

    std::printf("MIN %.3f %.3f %.3f\n", init_box.min_pt.x, init_box.min_pt.y, init_box.min_pt.z);
    std::printf("MAX %.3f %.3f %.3f\n", init_box.max_pt.x, init_box.max_pt.y, init_box.max_pt.z);
    std::printf("CENTRE %.3f %.3f %.3f\n", center.x, center.y, center.z);
    std::printf("PLUS GRAND COTE %.3f\n", max_side);
    std::printf("ECHELLE %.3f\n", scale);

    // 8 coins de la boîte englobante initiale
    std::vector<Vec3> box_corners;
    box_corners.reserve(8);
    const double xs[2] = {init_box.min_pt.x, init_box.max_pt.x};
    const double ys[2] = {init_box.min_pt.y, init_box.max_pt.y};
    const double zs[2] = {init_box.min_pt.z, init_box.max_pt.z};
    for (double x : xs) {
        for (double y : ys) {
            for (double z : zs) {
                box_corners.push_back({x, y, z});
            }
        }
    }

    for (long long angle_deg : angles) {
        const double rad = static_cast<double>(angle_deg) * DEG_TO_RAD;
        const double cos_a = std::cos(rad);
        const double sin_a = std::sin(rad);

        std::vector<Vec3> rot_points;
        rot_points.reserve(points.size());
        for (const Vec3& p : points) {
            rot_points.push_back(rotate_y(p, cos_a, sin_a));
        }

        std::vector<Vec3> rot_corners;
        rot_corners.reserve(8);
        for (const Vec3& c : box_corners) {
            rot_corners.push_back(rotate_y(c, cos_a, sin_a));
        }

        const AABB tight_box = compute_aabb(rot_points);
        const AABB rotated_box_aabb = compute_aabb(rot_corners);

        const double serree_lx = tight_box.max_pt.x - tight_box.min_pt.x;
        const double serree_lz = tight_box.max_pt.z - tight_box.min_pt.z;

        const double boite_lx = rotated_box_aabb.max_pt.x - rotated_box_aabb.min_pt.x;
        const double boite_lz = rotated_box_aabb.max_pt.z - rotated_box_aabb.min_pt.z;

        const double area_serree = serree_lx * serree_lz;
        const double area_boite = boite_lx * boite_lz;

        long long pct = 100LL;
        if (area_serree > 0.0) {
            const double p_raw = (area_boite / area_serree) * 100.0;
            pct = static_cast<long long>(std::floor(p_raw + 0.5));
        }

        std::printf("ANGLE %lld SERREE %.3f %.3f BOITE %.3f %.3f SURFACE %lld\n",
                    angle_deg, serree_lx, serree_lz, boite_lx, boite_lz, pct);
    }

    return 0;
}
