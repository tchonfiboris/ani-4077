#include <cmath>
#include <iostream>
#include <tuple>
#include <vector>

namespace {

struct Vec3 {
    double x;
    double y;
    double z;
};

struct ColorRGB {
    int r;
    int g;
    int b;

    bool operator==(const ColorRGB& other) const {
        return r == other.r && g == other.g && b == other.b;
    }
};

struct PosKey {
    double x;
    double y;
    double z;

    bool operator<(const PosKey& o) const {
        if (x != o.x) return x < o.x;
        if (y != o.y) return y < o.y;
        return z < o.z;
    }

    bool operator==(const PosKey& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
};

struct Vertex {
    PosKey pos;
    Vec3 n;
    double u;
    double v;
    Vec3 t;
    int tex_r;
    int tex_g;
    int tex_b;
};

int to_byte_01(double c) {
    return static_cast<int>(std::floor(c * 255.0 + 0.5));
}

double fract(double x) {
    return x - std::floor(x);
}

Vec3 normalize(Vec3 v) {
    const double len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return {v.x / len, v.y / len, v.z / len};
}

ColorRGB encode_dir_01(Vec3 d) {
    return {
        to_byte_01(d.x * 0.5 + 0.5),
        to_byte_01(d.y * 0.5 + 0.5),
        to_byte_01(d.z * 0.5 + 0.5)
    };
}

ColorRGB encode_uv(double u, double v) {
    return {
        to_byte_01(fract(u)),
        to_byte_01(fract(v)),
        to_byte_01(0.25)
    };
}

ColorRGB encode_texture(Vec3 n_unit, int tr, int tg, int tb) {
    const Vec3 light_dir = normalize({0.4, 0.8, 0.5});
    const double dot = n_unit.x * light_dir.x + n_unit.y * light_dir.y + n_unit.z * light_dir.z;
    const double j = (dot < 0.0) ? 0.0 : dot;
    const double factor = 0.35 + 0.65 * j;

    return {
        static_cast<int>(std::floor(static_cast<double>(tr) * factor + 0.5)),
        static_cast<int>(std::floor(static_cast<double>(tg) * factor + 0.5)),
        static_cast<int>(std::floor(static_cast<double>(tb) * factor + 0.5))
    };
}

} // namespace

int main() {
    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Vertex> verts(static_cast<size_t>(N));
    for (int i = 0; i < N; ++i) {
        Vertex& v = verts[static_cast<size_t>(i)];
        std::cin >> v.pos.x >> v.pos.y >> v.pos.z
                 >> v.n.x >> v.n.y >> v.n.z
                 >> v.u >> v.v
                 >> v.t.x >> v.t.y >> v.t.z
                 >> v.tex_r >> v.tex_g >> v.tex_b;
    }

    std::vector<PosKey> unique_positions;
    std::vector<ColorRGB> normals_colors(static_cast<size_t>(N));

    for (int i = 0; i < N; ++i) {
        const Vertex& v = verts[static_cast<size_t>(i)];
        const Vec3 nn = normalize(v.n);
        const Vec3 nt = normalize(v.t);

        const ColorRGB c_norm = encode_dir_01(nn);
        const ColorRGB c_uv = encode_uv(v.u, v.v);
        const ColorRGB c_tang = encode_dir_01(nt);
        const ColorRGB c_tex = encode_texture(nn, v.tex_r, v.tex_g, v.tex_b);

        normals_colors[static_cast<size_t>(i)] = c_norm;

        bool seen_pos = false;
        for (const PosKey& up : unique_positions) {
            if (up == v.pos) {
                seen_pos = true;
                break;
            }
        }
        if (!seen_pos) {
            unique_positions.push_back(v.pos);
        }

        std::cout << i
                  << " NORMALES " << c_norm.r << " " << c_norm.g << " " << c_norm.b
                  << " UV " << c_uv.r << " " << c_uv.g << " " << c_uv.b
                  << " TANGENTES " << c_tang.r << " " << c_tang.g << " " << c_tang.b
                  << " TEXTURE " << c_tex.r << " " << c_tex.g << " " << c_tex.b << "\n";
    }

    long long sharp_edges = 0;
    for (const PosKey& up : unique_positions) {
        bool has_col = false;
        ColorRGB ref_col{0, 0, 0};
        bool differs = false;

        for (int i = 0; i < N; ++i) {
            if (verts[static_cast<size_t>(i)].pos == up) {
                const ColorRGB cur = normals_colors[static_cast<size_t>(i)];
                if (!has_col) {
                    ref_col = cur;
                    has_col = true;
                } else if (!(cur == ref_col)) {
                    differs = true;
                    break;
                }
            }
        }
        if (differs) {
            ++sharp_edges;
        }
    }

    std::cout << "POSITIONS " << unique_positions.size() << " SOMMETS " << N << "\n";
    std::cout << "ARETES VIVES " << sharp_edges << "\n";

    return 0;
}
