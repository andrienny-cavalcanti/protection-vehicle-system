#ifndef PROTECTION_APPLICATION_HPP
#define PROTECTION_APPLICATION_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "vehicle.hpp"
#include "vehicle_repository.hpp"

class protection_application {

private:
    vehicle_repository& repository_;
    std::vector<std::unique_ptr<Vehicle>> vehicles_;

public:
    explicit protection_application(
        vehicle_repository& repository
    );

    void save_vehicles(
        const std::vector<std::unique_ptr<Vehicle>>& vehicles
    );

    std::vector<std::unique_ptr<Vehicle>>
    load_vehicles();

    // Operações usadas pela GUI sobre o estado da aplicação.
    void add_car(
        const std::string& plate,
        const std::string& model,
        int year,
        int number_of_doors
    );

    void add_motorcycle(
        const std::string& plate,
        const std::string& model,
        int year,
        int cylinder_capacity
    );

    bool remove_vehicle(const std::string& plate);

    void save_current();
    void load_current();

    double current_total_protection_value() const;

    std::vector<std::string> current_vehicle_descriptions() const;

    std::size_t vehicle_count() const noexcept;

    const std::vector<std::unique_ptr<Vehicle>>&
    current_vehicles() const noexcept;
};

#endif
