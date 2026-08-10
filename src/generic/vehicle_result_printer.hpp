#ifndef VEHICLE_RESULT_PRINTER_HPP
#define VEHICLE_RESULT_PRINTER_HPP

#include <iostream>
#include <type_traits>
#include <variant>

#include "vehicle_result.hpp"

inline void print_vehicle_result(
    const vehicle_result& result
) {
    std::visit(
        [](const auto& value) {

            using result_type =
                std::decay_t<decltype(value)>;

            if constexpr (
                std::is_same_v<
                    result_type,
                    vehicle_success
                >
            ) {

                std::cout
                    << "\nVehicle found successfully.\n";

                value.vehicle->display_info();

            } else {

                std::cout
                    << "\nSearch error: "
                    << value.message
                    << "\n";
            }
        },
        result
    );
}

#endif