#ifndef VEHICLE_RECORD_JSON_HPP
#define VEHICLE_RECORD_JSON_HPP

#include <nlohmann/json.hpp>

#include "vehicle_record.hpp"

inline void to_json(
    nlohmann::json& json,
    const vehicle_record& record
) {
    json = nlohmann::json{
        {"version", record.version},
        {"type", record.type},
        {"plate", record.plate},
        {"model", record.model},
        {"year", record.year},
        {"doors", record.doors},
        {"cylinder_capacity", record.cylinder_capacity}
    };
}


inline void from_json(
    const nlohmann::json& json,
    vehicle_record& record
) {
    json.at("version").get_to(record.version);
    json.at("type").get_to(record.type);
    json.at("plate").get_to(record.plate);
    json.at("model").get_to(record.model);
    json.at("year").get_to(record.year);

    if (json.contains("doors")) {
        json.at("doors").get_to(record.doors);
    }

    if (json.contains("cylinder_capacity")) {
        json.at("cylinder_capacity")
            .get_to(record.cylinder_capacity);
    }
}

#endif