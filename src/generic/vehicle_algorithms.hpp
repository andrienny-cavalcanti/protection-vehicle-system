#ifndef VEHICLE_ALGORITHMS_HPP
#define VEHICLE_ALGORITHMS_HPP

#include <concepts>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

#include "vehicle.hpp"

// ============================================================
// CONCEPT
// ============================================================
//
// Define o requisito mínimo para um tipo ser considerado
// calculable_vehicle: ele precisa possuir o método
// calculate_protection_value() retornando algo conversível
// para double.
//

template <typename T>
concept calculable_vehicle = requires(const T& vehicle) {

    {
        vehicle.calculate_protection_value()
    } -> std::convertible_to<double>;

};


// ============================================================
// TEMPLATE + CONCEPT
// ============================================================
//
// O template só aceita tipos que satisfazem calculable_vehicle.
//

template <calculable_vehicle T>
double calculate_total_protection_value(
    const std::vector<T>& vehicles
) {
    return std::accumulate(
        vehicles.begin(),
        vehicles.end(),
        0.0,
        [](double total, const T& vehicle) {

            return total +
                   vehicle.calculate_protection_value();
        }
    );
}


// ============================================================
// RANGES PIPELINE
// ============================================================
//
// Pipeline utilizando dois adaptadores:
// 1. views::filter
// 2. views::transform
//
// O pipeline seleciona apenas os veículos que possuem valor
// de proteção positivo e depois transforma os objetos em
// seus modelos.
//

inline std::vector<std::string>
extract_models_with_ranges(
    const std::vector<const Vehicle*>& vehicles
) {
    auto pipeline =
        vehicles
        | std::views::filter(
            [](const Vehicle* vehicle) {

                return vehicle != nullptr &&
                       vehicle->calculate_protection_value() > 0;
            }
        )
        | std::views::transform(
            [](const Vehicle* vehicle) {

                return vehicle->get_model();
            }
        );

    std::vector<std::string> models;

    for (const auto& model : pipeline) {
        models.push_back(model);
    }

    return models;
}

#endif