#ifndef VEHICLE_SEARCH_HPP
#define VEHICLE_SEARCH_HPP

#include <optional>
#include <string>
#include <vector>

#include "vehicle.hpp"
#include "errors/domain_errors.hpp"

inline std::optional<const Vehicle*> find_vehicle_by_plate(
    const std::vector<const Vehicle*>& vehicles,
    const std::string& plate
) {
    for (const Vehicle* vehicle : vehicles) {

        if (vehicle != nullptr &&
            vehicle->get_plate() == plate) {

            return vehicle;
        }
    }

    return std::nullopt;
}

inline const Vehicle& require_vehicle_by_plate(
    const std::vector<const Vehicle*>& vehicles,
    const std::string& plate
) {
    const auto found =
        find_vehicle_by_plate(vehicles, plate);

    if (!found.has_value()) {
        throw vehicle_not_found_error(
            "Vehicle with plate '" + plate + "' was not found."
        );
    }

    return **found;
}

#endif
