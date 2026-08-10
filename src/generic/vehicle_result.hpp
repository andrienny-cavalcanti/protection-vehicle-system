#ifndef VEHICLE_RESULT_HPP
#define VEHICLE_RESULT_HPP

#include <string>
#include <variant>

#include "vehicle.hpp"

struct vehicle_success {

    const Vehicle* vehicle;
};


struct vehicle_failure {

    std::string message;
};


using vehicle_result =
    std::variant<
        vehicle_success,
        vehicle_failure
    >;

#endif