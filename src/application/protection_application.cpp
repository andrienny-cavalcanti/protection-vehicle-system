#include "protection_application.hpp"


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