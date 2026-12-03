#include <iostream>
#include <string>

int main() {
    const int count = 7;
    const std::string names[count] = {
        "SOUMIS",
        "DESSINES",
        "REFUSES",
        "DEMANDEES",
        "EMISES",
        "NUANCEUR",
        "TEXTURE"
    };

    long long values[count];
    for (int i = 0; i < count; ++i) {
        if (!(std::cin >> values[i])) {
            return 1;
        }
    }

    long long W = 0;
    if (!(std::cin >> W)) {
        return 1;
    }

    long long M = values[0];
    for (int i = 1; i < count; ++i) {
        if (values[i] > M) {
            M = values[i];
        }
    }

    std::cout << "ECHELLE " << M << '\n';

    for (int i = 0; i < count; ++i) {
        long long length = 0;
        if (M > 0 && values[i] > 0) {
            length = (values[i] * W) / M;
            if (length == 0) {
                length = 1;
            }
        }
        std::cout << names[i] << ' ' << length << '\n';
    }

    if (values[2] > 0) {
        std::cout << "ALERTE OUI\n";
    } else {
        std::cout << "ALERTE NON\n";
    }

    return 0;
}