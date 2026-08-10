#ifndef PROTECTION_APPLICATION_HPP
#define PROTECTION_APPLICATION_HPP

#include <memory>
#include <vector>

#include "vehicle.hpp"
#include "vehicle_repository.hpp"

class protection_application {

private:

    vehicle_repository& repository_;

public:

    explicit protection_application(
        vehicle_repository& repository
    );

    void save_vehicles(
        const std::vector<std::unique_ptr<Vehicle>>& vehicles
    );

    std::vector<std::unique_ptr<Vehicle>>
    load_vehicles();
};

#endif