#ifndef CAR_VEHICLE_HPP
#define CAR_VEHICLE_HPP

#include <string>

#include "vehicle.hpp"
#include "interfaces/inspectable.hpp"
#include "generic/instance_counter.hpp"

class CarVehicle
    : public Vehicle,
      public Inspectable,
      public instance_counter<CarVehicle> {

private:
    int number_of_doors_;

public:
    CarVehicle(
        const std::string& plate,
        const std::string& model,
        int year,
        int number_of_doors
    );

    ~CarVehicle() override;

    int get_number_of_doors() const;

    double calculate_protection_value() const override;

    void display_info() const override;

    void inspect() const override;
};

#endif