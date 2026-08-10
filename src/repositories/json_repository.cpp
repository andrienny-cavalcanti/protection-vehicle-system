#include "json_repository.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

#include <nlohmann/json.hpp>

#include "car_vehicle.hpp"
#include "motorcycle.hpp"
#include "vehicle_factory.hpp"
#include "vehicle_record_json.hpp"


json_repository::json_repository(
    std::filesystem::path file_path
)
    : file_path_(std::move(file_path))
{
}


void json_repository::save(
    const std::vector<std::unique_ptr<Vehicle>>& vehicles
) {
    nlohmann::json json;

    json["version"] = 1;

    json["vehicles"] =
        nlohmann::json::array();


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

            throw std::runtime_error(
                "Unsupported Vehicle subtype."
            );
        }

        json["vehicles"].push_back(record);
    }


    std::ofstream output(file_path_);

    if (!output) {

        throw std::runtime_error(
            "Could not open JSON file for writing."
        );
    }

    output
        << json.dump(4)
        << '\n';
}


std::vector<std::unique_ptr<Vehicle>>
json_repository::load() {

    std::ifstream input(file_path_);

    if (!input) {

        throw std::runtime_error(
            "Could not open JSON file for reading."
        );
    }


    nlohmann::json json;

    input >> json;


    const int version =
        json.at("version").get<int>();


    if (version != 1) {

        throw std::runtime_error(
            "Unsupported JSON format version."
        );
    }


    std::vector<std::unique_ptr<Vehicle>>
        vehicles;


    for (const auto& item :
         json.at("vehicles")) {

        const vehicle_record record =
            item.get<vehicle_record>();

        vehicles.push_back(
            vehicle_from_record(record)
        );
    }


    return vehicles;
}