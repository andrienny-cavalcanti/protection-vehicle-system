#include <vector>

#include "generic/vehicle_algorithms.hpp"

int main() {
    // Exemplo propositalmente invalido para demonstrar o Concept.
    // int nao possui calculate_protection_value().
    std::vector<int> invalid_values{1, 2, 3};
    return static_cast<int>(
        calculate_total_protection_value(invalid_values)
    );
}
