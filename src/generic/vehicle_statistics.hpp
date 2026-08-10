#ifndef VEHICLE_STATISTICS_HPP
#define VEHICLE_STATISTICS_HPP

#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

#include "vehicle.hpp"


inline std::vector<const Vehicle*> sort_by_protection_value(
    std::vector<const Vehicle*> vehicles
) {
    std::sort(
        vehicles.begin(),
        vehicles.end(),
        [](const Vehicle* first, const Vehicle* second) {

            return first->calculate_protection_value()
                > second->calculate_protection_value();
        }
    );

    return vehicles;
}


inline std::size_t count_above_value(
    const std::vector<const Vehicle*>& vehicles,
    double limit
) {
    return std::count_if(
        vehicles.begin(),
        vehicles.end(),
        [limit](const Vehicle* vehicle) {

            return vehicle != nullptr &&
                   vehicle->calculate_protection_value() > limit;
        }
    );
}


inline double calculate_total_value(
    const std::vector<const Vehicle*>& vehicles
) {
    return std::accumulate(
        vehicles.begin(),
        vehicles.end(),
        0.0,
        [](double total, const Vehicle* vehicle) {

            if (vehicle == nullptr) {
                return total;
            }

            return total +
                   vehicle->calculate_protection_value();
        }
    );
}


inline std::vector<std::string> extract_models(
    const std::vector<const Vehicle*>& vehicles
) {
    std::vector<std::string> models;

    models.resize(vehicles.size());

    std::transform(
        vehicles.begin(),
        vehicles.end(),
        models.begin(),
        [](const Vehicle* vehicle) {

            if (vehicle == nullptr) {
                return std::string{"Unknown"};
            }

            return vehicle->get_model();
        }
    );

    return models;
}

#endif