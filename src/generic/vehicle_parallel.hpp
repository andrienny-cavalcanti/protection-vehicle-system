#ifndef VEHICLE_PARALLEL_HPP
#define VEHICLE_PARALLEL_HPP

#include <cstddef>
#include <future>
#include <mutex>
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
    parallel_calculation_result result{0.0, 0};
    std::mutex result_mutex;
    std::vector<std::future<void>> futures;

    futures.reserve(vehicles.size());

    /*
     * Cada veiculo e processado de forma independente.
     * A unica parte compartilhada e o resultado agregado,
     * protegido por mutex.
     */
    for (const Vehicle* vehicle : vehicles) {

        futures.push_back(
            std::async(
                std::launch::async,
                [vehicle, &result, &result_mutex]() {

                    if (vehicle == nullptr) {
                        return;
                    }

                    const double partial_value =
                        vehicle->calculate_protection_value();

                    std::lock_guard<std::mutex> lock(result_mutex);

                    result.total_value += partial_value;
                    ++result.processed_count;
                }
            )
        );
    }

    /*
     * future.get() aguarda todas as tarefas e tambem
     * propaga qualquer excecao produzida por uma tarefa.
     */
    for (auto& future : futures) {
        future.get();
    }

    return result;
}

#endif
