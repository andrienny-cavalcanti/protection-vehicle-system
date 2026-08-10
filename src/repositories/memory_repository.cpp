#include "memory_repository.hpp"

#include <memory>

#include "car_vehicle.hpp"
#include "motorcycle.hpp"
#include "vehicle_factory.hpp"


void memory_repository::save(
    const std::vector<std::unique_ptr<Vehicle>>& vehicles
) {
    records_.clear();

    for (const auto& vehicle : vehicles) {

        if (vehicle == nullptr) {
            continue;
        }

        vehicle_record record;

        record.version = 1;

        record.plate =
            vehicle->get_plate();

        record.model =
            vehicle->get_model();

        record.year =
            vehicle->get_year();


        if (const auto* car =
                dynamic_cast<const CarVehicle*>(
                    vehicle.get()
                )) {

            record.type = "car";

            record.doors =
                car->get_number_of_doors();

        } else if (
            const auto* motorcycle =
                dynamic_cast<const Motorcycle*>(
                    vehicle.get()
                )
        ) {

            record.type = "motorcycle";

            record.cylinder_capacity =
                motorcycle->get_cylinder_capacity();

        } else {

            record.type = "vehicle";
        }

        records_.push_back(record);
    }
}


std::vector<std::unique_ptr<Vehicle>>
memory_repository::load() {

    std::vector<std::unique_ptr<Vehicle>> vehicles;

    for (const auto& record : records_) {

        vehicles.push_back(
            vehicle_from_record(record)
        );
    }

    return vehicles;
}