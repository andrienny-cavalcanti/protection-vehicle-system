#ifndef VEHICLE_HPP
#define VEHICLE_HPP

#include <string>

class Vehicle {

protected:

    std::string plate_;
    std::string model_;
    int year_;

public:

    Vehicle(
        const std::string& plate,
        const std::string& model,
        int year
    );

    virtual ~Vehicle();

    std::string get_plate() const;
    std::string get_model() const;
    int get_year() const;

    virtual double calculate_protection_value() const = 0;

    virtual void display_info() const;
};

#endif