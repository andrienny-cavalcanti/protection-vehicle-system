#include "car_vehicle.hpp"

#include <iostream>

CarVehicle::CarVehicle(
    const std::string& plate,
    const std::string& model,
    int year,
    int number_of_doors
)
    : Vehicle(
        plate,
        model,
        year
    ),
      number_of_doors_(number_of_doors)
{
}

CarVehicle::~CarVehicle() {

    std::cout
        << "~CarVehicle destroyed."
        << std::endl;
}

int CarVehicle::get_number_of_doors() const {
    return number_of_doors_;
}

double CarVehicle::calculate_protection_value() const {

    return 150.0
        + (2026 - year_) * 10.0;
}

void CarVehicle::display_info() const {

    Vehicle::display_info();

    std::cout
        << "Type: Car"
        << "\nNumber of doors: "
        << number_of_doors_
        << "\n";
}

void CarVehicle::inspect() const {

    std::cout
        << "Inspecting car: "
        << model_
        << "\n";

    std::cout
        << "Inspection completed successfully."
        << std::endl;
}