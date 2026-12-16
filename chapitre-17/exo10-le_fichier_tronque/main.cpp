#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace {

bool is_valid_number(const std::string& tok) {
    if (tok.empty()) {
        return false;
    }
    size_t idx = 0;
    if (tok[idx] == '-' || tok[idx] == '+') {
        ++idx;
    }
    if (idx >= tok.size()) {
        return false;
    }
    bool has_digit = false;
    bool has_dot = false;
    for (; idx < tok.size(); ++idx) {
        const char ch = tok[idx];
        if (ch >= '0' && ch <= '9') {
            has_digit = true;
        } else if (ch == '.') {
            if (has_dot) {
                return false;
            }
            has_dot = true;
        } else {
            return false;
        }
    }
    return has_digit;
}

bool parse_int64(const std::string& tok, long long& out) {
    if (tok.empty()) {
        return false;
    }
    size_t idx = 0;
    bool neg = false;
    if (tok[idx] == '-') {
        neg = true;
        ++idx;
    } else if (tok[idx] == '+') {
        ++idx;
    }
    if (idx >= tok.size()) {
        return false;
    }
    long long val = 0;
    for (; idx < tok.size(); ++idx) {
        const char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10LL + static_cast<long long>(ch - '0');
    }
    out = neg ? -val : val;
    return true;
}

struct ParsedCoin {
    bool has_p = false;
    long long raw_p = 0;
    bool has_t = false;
    long long raw_t = 0;
    bool has_n = false;
    long long raw_n = 0;
};

bool parse_coin(const std::string& tok, ParsedCoin& coin) {
    if (tok.empty()) {
        return false;
    }

    size_t first_slash = tok.find('/');
    if (first_slash == std::string::npos) {
        // Forme : p
        long long p_val = 0;
        if (!parse_int64(tok, p_val)) {
            return false;
        }
        coin.has_p = true;
        coin.raw_p = p_val;
        coin.has_t = false;
        coin.has_n = false;
        return true;
    }

    size_t second_slash = tok.find('/', first_slash + 1);
    if (second_slash == std::string::npos) {
        // Forme : p/t
        const std::string p_str = tok.substr(0, first_slash);
        const std::string t_str = tok.substr(first_slash + 1);
        if (p_str.empty() || t_str.empty()) {
            return false;
        }
        long long p_val = 0;
        long long t_val = 0;
        if (!parse_int64(p_str, p_val) || !parse_int64(t_str, t_val)) {
            return false;
        }
        coin.has_p = true;
        coin.raw_p = p_val;
        coin.has_t = true;
        coin.raw_t = t_val;
        coin.has_n = false;
        return true;
    }

    // Il ne doit pas y avoir un troisième '/'
    if (tok.find('/', second_slash + 1) != std::string::npos) {
        return false;
    }

    // Forme : p//n ou p/t/n
    const std::string p_str = tok.substr(0, first_slash);
    const std::string t_str = tok.substr(first_slash + 1, second_slash - first_slash - 1);
    const std::string n_str = tok.substr(second_slash + 1);

    if (p_str.empty() || n_str.empty()) {
        return false;
    }

    long long p_val = 0;
    long long n_val = 0;
    if (!parse_int64(p_str, p_val) || !parse_int64(n_str, n_val)) {
        return false;
    }

    coin.has_p = true;
    coin.raw_p = p_val;
    coin.has_n = true;
    coin.raw_n = n_val;

    if (t_str.empty()) {
        // Forme : p//n
        coin.has_t = false;
    } else {
        // Forme : p/t/n
        long long t_val = 0;
        if (!parse_int64(t_str, t_val)) {
            return false;
        }
        coin.has_t = true;
        coin.raw_t = t_val;
    }

    return true;
}

bool resolve_index(long long raw_idx, long long list_size, long long& resolved) {
    if (raw_idx == 0 || list_size <= 0) {
        return false;
    }
    if (raw_idx > 0) {
        if (raw_idx > list_size) {
            return false;
        }
        resolved = raw_idx;
        return true;
    }
    // raw_idx < 0 : -1 désigne list_size
    const long long target = list_size + 1LL + raw_idx;
    if (target < 1LL || target > list_size) {
        return false;
    }
    resolved = target;
    return true;
}

std::vector<std::string> split_whitespace(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

} // namespace

int main() {
    long long pos_count = 0;
    long long uv_count = 0;
    long long norm_count = 0;
    long long tri_count = 0;
    long long defects = 0;

    using Triplet = std::tuple<long long, long long, long long>;
    std::vector<Triplet> unique_vertices;

    auto add_vertex_if_unique = [&unique_vertices](const Triplet& tr) {
        for (const Triplet& existing : unique_vertices) {
            if (existing == tr) {
                return;
            }
        }
        unique_vertices.push_back(tr);
    };

    std::string line;
    long long line_num = 0;

    while (std::getline(std::cin, line)) {
        ++line_num;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        const std::vector<std::string> tokens = split_whitespace(line);
        if (tokens.empty()) {
            continue;
        }

        const std::string& kind = tokens[0];

        if (kind == "v" || kind == "vt" || kind == "vn") {
            const size_t needed = (kind == "vt") ? 2U : 3U;
            if (tokens.size() < 1U + needed) {
                std::cout << "LIGNE " << line_num << " DONNEE INCOMPLETE\n";
                ++defects;
                continue;
            }
            bool ok = true;
            for (size_t i = 1U; i <= needed; ++i) {
                if (!is_valid_number(tokens[i])) {
                    ok = false;
                    break;
                }
            }
            if (!ok) {
                std::cout << "LIGNE " << line_num << " DONNEE INCOMPLETE\n";
                ++defects;
                continue;
            }

            if (kind == "v") {
                ++pos_count;
            } else if (kind == "vt") {
                ++uv_count;
            } else {
                ++norm_count;
            }
        } else if (kind == "f") {
            const size_t coin_count = tokens.size() - 1U;
            std::vector<ParsedCoin> coins;
            coins.reserve(coin_count);

            bool malformed = false;
            for (size_t i = 1U; i < tokens.size(); ++i) {
                ParsedCoin pc{};
                if (!parse_coin(tokens[i], pc)) {
                    malformed = true;
                    break;
                }
                coins.push_back(pc);
            }

            if (malformed) {
                std::cout << "LIGNE " << line_num << " COIN MAL FORME\n";
                ++defects;
                continue;
            }

            if (coins.size() < 3U) {
                std::cout << "LIGNE " << line_num << " FACE INCOMPLETE\n";
                ++defects;
                continue;
            }

            if (coins.size() > 4U) {
                std::cout << "LIGNE " << line_num << " FACE TROP GRANDE\n";
                ++defects;
                continue;
            }

            std::vector<Triplet> resolved_triplets;
            resolved_triplets.reserve(coins.size());
            bool out_of_range = false;

            for (const ParsedCoin& pc : coins) {
                long long rp = 0;
                long long rt = 0;
                long long rn = 0;

                if (!resolve_index(pc.raw_p, pos_count, rp)) {
                    out_of_range = true;
                    break;
                }
                if (pc.has_t) {
                    if (!resolve_index(pc.raw_t, uv_count, rt)) {
                        out_of_range = true;
                        break;
                    }
                }
                if (pc.has_n) {
                    if (!resolve_index(pc.raw_n, norm_count, rn)) {
                        out_of_range = true;
                        break;
                    }
                }

                resolved_triplets.emplace_back(rp, rt, rn);
            }

            if (out_of_range) {
                std::cout << "LIGNE " << line_num << " INDEX HORS LISTE\n";
                ++defects;
                continue;
            }

            for (const Triplet& tr : resolved_triplets) {
                add_vertex_if_unique(tr);
            }
            tri_count += (coins.size() == 3U) ? 1LL : 2LL;
        }
    }

    const long long sommets = static_cast<long long>(unique_vertices.size());
    const long long rapport = (pos_count > 0LL) ? ((sommets * 100LL) / pos_count) : 0LL;

    std::cout << "POSITIONS " << pos_count
              << " UV " << uv_count
              << " NORMALES " << norm_count << "\n";
    std::cout << "SOMMETS " << sommets
              << " TRIANGLES " << tri_count << "\n";
    std::cout << "RAPPORT " << rapport << "\n";
    if (defects == 0LL) {
        std::cout << "ETAT COMPLET\n";
    } else {
        std::cout << "ETAT DEFAUTS " << defects << "\n";
    }

    return 0;
}
