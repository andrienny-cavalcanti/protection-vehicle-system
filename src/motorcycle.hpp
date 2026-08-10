#ifndef MOTORCYCLE_HPP
#define MOTORCYCLE_HPP

#include <string>

#include "vehicle.hpp"
#include "generic/instance_counter.hpp"

class Motorcycle
    : public Vehicle,
      public instance_counter<Motorcycle> {

private:
    int cylinder_capacity_;

public:
    Motorcycle(
        const std::string& plate,
        const std::string& model,
        int year,
        int cylinder_capacity
    );

    ~Motorcycle() override;

    int get_cylinder_capacity() const;

    double calculate_protection_value() const override;

    void display_info() const override;
};

#endif