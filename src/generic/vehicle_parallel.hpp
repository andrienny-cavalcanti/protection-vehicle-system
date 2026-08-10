#ifndef VEHICLE_PARALLEL_HPP
#define VEHICLE_PARALLEL_HPP

#include <cstddef>
#include <future>
#include <vector>

#include "vehicle.hpp"

struct parallel_calculation_result {

    double total_value;
    std::size_t processed_count;
};

inline parallel_calculation_result
calculate_parallel_protection_values(
    const std::vector<const Vehicle*>& vehicles
) {
    std::vector<std::future<double>> futures;

    futures.reserve(vehicles.size());

    /*
     * Cada veículo é processado de forma independente
     * em uma tarefa assíncrona.
     */
    for (const Vehicle* vehicle : vehicles) {

        futures.push_back(
            std::async(
                std::launch::async,
                [vehicle]() {

                    if (vehicle == nullptr) {
                        return 0.0;
                    }

                    return vehicle->calculate_protection_value();
                }
            )
        );
    }

    /*
     * Os resultados são coletados posteriormente.
     *
     * A agregação ocorre nesta thread, após future.get(),
     * evitando acesso concorrente ao acumulador.
     */
    double total_value = 0.0;
    std::size_t processed_count = 0;

    for (auto& future : futures) {

        const double partial_value =
            future.get();

        total_value += partial_value;

        ++processed_count;
    }

    return {
        total_value,
        processed_count
    };
}

#endif