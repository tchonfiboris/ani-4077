#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Field {
    std::string name;
    long long count;
    long long start_float;
};

struct AttrCall {
    long long size;
    std::string field_name;
};

} // namespace

int main() {
    int C;
    if (!(std::cin >> C)) {
        return 0;
    }

    std::vector<Field> fields;
    fields.reserve(static_cast<size_t>(C));

    long long total_floats = 0;
    for (int i = 0; i < C; ++i) {
        std::string name;
        long long k;
        std::cin >> name >> k;
        fields.push_back(Field{name, k, total_floats});
        total_floats += k;
    }

    auto find_field = [&fields](const std::string& name) -> const Field* {
        for (const Field& f : fields) {
            if (f.name == name) {
                return &f;
            }
        }
        return nullptr;
    };

    auto float_label_at = [&fields, total_floats](long long global_idx) -> std::string {
        if (global_idx >= total_floats) {
            return "SUIVANT";
        }
        for (const Field& f : fields) {
            if (global_idx < f.start_float + f.count) {
                const long long local_idx = global_idx - f.start_float;
                return f.name + "." + std::to_string(local_idx);
            }
        }
        return "SUIVANT";
    };

    int A;
    if (!(std::cin >> A)) {
        return 0;
    }

    std::map<long long, AttrCall> calls_by_loc;
    for (int i = 0; i < A; ++i) {
        long long loc;
        long long taille;
        std::string champ;
        std::cin >> loc >> taille >> champ;
        calls_by_loc[loc] = AttrCall{taille, champ};
    }

    int S;
    if (!(std::cin >> S)) {
        return 0;
    }

    const long long pas = 4LL * total_floats;
    std::cout << "PAS " << pas << "\n";
    for (const Field& f : fields) {
        std::cout << f.name << " DECALAGE " << (4LL * f.start_float) << "\n";
    }

    long long justes = 0;
    long long fautes = 0;

    for (int i = 0; i < S; ++i) {
        long long loc;
        std::string nom;
        long long composantes;
        std::cin >> loc >> nom >> composantes;

        const auto it = calls_by_loc.find(loc);
        if (it == calls_by_loc.end()) {
            std::cout << nom << " LIT CONSTANTE\n";
            ++fautes;
            continue;
        }

        const AttrCall& call = it->second;
        const Field* target_field = find_field(call.field_name);

        std::cout << nom << " LIT";
        for (long long k = 0; k < composantes; ++k) {
            if (k < call.size) {
                const long long start_idx = (target_field != nullptr) ? target_field->start_float : 0LL;
                std::cout << " " << float_label_at(start_idx + k);
            } else {
                std::cout << " " << ((k == 3) ? "1" : "0");
            }
        }
        std::cout << "\n";

        const bool is_valid = (target_field != nullptr) &&
                              (call.size == composantes) &&
                              (target_field->count == composantes);
        if (is_valid) {
            ++justes;
        } else {
            ++fautes;
        }
    }

    std::cout << "JUSTES " << justes << " FAUTES " << fautes << "\n";

    return 0;
}
