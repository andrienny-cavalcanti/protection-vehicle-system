#ifndef VEHICLE_RECORD_HPP
#define VEHICLE_RECORD_HPP

#include <string>

struct vehicle_record {

    int version = 1;

    std::string type;

    std::string plate;

    std::string model;

    int year = 0;

    int doors = 0;

    int cylinder_capacity = 0;
};

#endif