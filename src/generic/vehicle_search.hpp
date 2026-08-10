#ifndef VEHICLE_SEARCH_HPP
#define VEHICLE_SEARCH_HPP

#include <optional>
#include <string>
#include <vector>

#include "vehicle.hpp"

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

#endif