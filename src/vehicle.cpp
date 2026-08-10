#include "vehicle.hpp"

#include <iostream>

Vehicle::Vehicle(
    const std::string& plate,
    const std::string& model,
    int year
)
    : plate_(plate),
      model_(model),
      year_(year)
{
    std::cout
        << "Vehicle created: "
        << model_
        << std::endl;
}

Vehicle::~Vehicle() {

    std::cout
        << "~Vehicle destroyed: "
        << model_
        << std::endl;
}

std::string Vehicle::get_plate() const {
    return plate_;
}

std::string Vehicle::get_model() const {
    return model_;
}

int Vehicle::get_year() const {
    return year_;
}

void Vehicle::display_info() const {

    std::cout
        << "Plate: "
        << plate_
        << "\nModel: "
        << model_
        << "\nYear: "
        << year_
        << "\n";
}