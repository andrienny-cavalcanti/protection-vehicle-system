#include "protection_application.hpp"

#include <algorithm>
#include <sstream>
#include <utility>

#include "car_vehicle.hpp"
#include "errors/domain_errors.hpp"
#include "motorcycle.hpp"

protection_application::protection_application(
    vehicle_repository& repository
)
    : repository_(repository)
{
}

void protection_application::save_vehicles(
    const std::vector<std::unique_ptr<Vehicle>>& vehicles
) {
    repository_.save(vehicles);
}

std::vector<std::unique_ptr<Vehicle>>
protection_application::load_vehicles() {
    return repository_.load();
}

void protection_application::add_car(
    const std::string& plate,
    const std::string& model,
    int year,
    int number_of_doors
) {
    validate_vehicle_data(plate, model, year);

    if (number_of_doors <= 0) {
        throw invalid_vehicle_error(
            "Car must have at least one door."
        );
    }

    vehicles_.push_back(
        std::make_unique<CarVehicle>(
            plate,
            model,
            year,
            number_of_doors
        )
    );
}

void protection_application::add_motorcycle(
    const std::string& plate,
    const std::string& model,
    int year,
    int cylinder_capacity
) {
    validate_vehicle_data(plate, model, year);

    if (cylinder_capacity <= 0) {
        throw invalid_vehicle_error(
            "Motorcycle cylinder capacity must be positive."
        );
    }

    vehicles_.push_back(
        std::make_unique<Motorcycle>(
            plate,
            model,
            year,
            cylinder_capacity
        )
    );
}

bool protection_application::remove_vehicle(
    const std::string& plate
) {
    const auto it = std::find_if(
        vehicles_.begin(),
        vehicles_.end(),
        [&plate](const auto& vehicle) {
            return vehicle != nullptr &&
                   vehicle->get_plate() == plate;
        }
    );

    if (it == vehicles_.end()) {
        return false;
    }

    vehicles_.erase(it);
    return true;
}

void protection_application::save_current() {
    repository_.save(vehicles_);
}

void protection_application::load_current() {
    vehicles_ = repository_.load();
}

double protection_application::current_total_protection_value() const {
    double total = 0.0;

    for (const auto& vehicle : vehicles_) {
        if (vehicle != nullptr) {
            total += vehicle->calculate_protection_value();
        }
    }

    return total;
}

std::vector<std::string>
protection_application::current_vehicle_descriptions() const {
    std::vector<std::string> descriptions;
    descriptions.reserve(vehicles_.size());

    for (const auto& vehicle : vehicles_) {
        if (vehicle == nullptr) {
            continue;
        }

        std::ostringstream stream;
        stream << vehicle->get_plate()
               << " | "
               << vehicle->get_model()
               << " | "
               << vehicle->get_year()
               << " | R$ "
               << vehicle->calculate_protection_value();

        if (const auto* car =
                dynamic_cast<const CarVehicle*>(vehicle.get())) {
            stream << " | carro | "
                   << car->get_number_of_doors()
                   << " portas";
        } else if (const auto* motorcycle =
                       dynamic_cast<const Motorcycle*>(vehicle.get())) {
            stream << " | motocicleta | "
                   << motorcycle->get_cylinder_capacity()
                   << " cc";
        }

        descriptions.push_back(stream.str());
    }

    return descriptions;
}

std::size_t protection_application::vehicle_count() const noexcept {
    return vehicles_.size();
}

const std::vector<std::unique_ptr<Vehicle>>&
protection_application::current_vehicles() const noexcept {
    return vehicles_;
}
