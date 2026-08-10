#include "motorcycle.hpp"

#include <iostream>

Motorcycle::Motorcycle(
    const std::string& plate,
    const std::string& model,
    int year,
    int cylinder_capacity
)
    : Vehicle(
        plate,
        model,
        year
    ),
      cylinder_capacity_(cylinder_capacity)
{
    std::cout
        << "Motorcycle created."
        << std::endl;
}

Motorcycle::~Motorcycle() {

    std::cout
        << "~Motorcycle destroyed."
        << std::endl;
}

int Motorcycle::get_cylinder_capacity() const {
    return cylinder_capacity_;
}

double Motorcycle::calculate_protection_value() const {

    return 100.0
        + cylinder_capacity_ * 0.25;
}

void Motorcycle::display_info() const {

    Vehicle::display_info();

    std::cout
        << "Type: Motorcycle"
        << "\nCylinder capacity: "
        << cylinder_capacity_
        << " cc"
        << "\nProtection value: R$ "
        << calculate_protection_value()
        << "\n";
}