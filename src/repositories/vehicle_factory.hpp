#ifndef VEHICLE_FACTORY_HPP
#define VEHICLE_FACTORY_HPP

#include <memory>
#include <stdexcept>

#include "car_vehicle.hpp"
#include "motorcycle.hpp"
#include "vehicle_record.hpp"

inline std::unique_ptr<Vehicle>
vehicle_from_record(
    const vehicle_record& record
) {
    if (record.version != 1) {

        throw std::runtime_error(
            "Unsupported vehicle record version: " +
            std::to_string(record.version)
        );
    }

    if (record.type == "car") {

        return std::make_unique<CarVehicle>(
            record.plate,
            record.model,
            record.year,
            record.doors
        );
    }

    if (record.type == "motorcycle") {

        return std::make_unique<Motorcycle>(
            record.plate,
            record.model,
            record.year,
            record.cylinder_capacity
        );
    }

    throw std::runtime_error(
        "Unknown vehicle type: " +
        record.type
    );
}

#endif