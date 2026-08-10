#ifndef VEHICLE_RESULT_HANDLER_HPP
#define VEHICLE_RESULT_HANDLER_HPP

#include <string>
#include <variant>
#include <vector>

#include "vehicle.hpp"
#include "vehicle_result.hpp"

inline vehicle_result search_vehicle(
    const std::vector<const Vehicle*>& vehicles,
    const std::string& plate
) {
    for (const Vehicle* vehicle : vehicles) {

        if (vehicle != nullptr &&
            vehicle->get_plate() == plate) {

            return vehicle_success{vehicle};
        }
    }

    return vehicle_failure{
        "Vehicle with plate '" + plate + "' was not found."
    };
}

#endif