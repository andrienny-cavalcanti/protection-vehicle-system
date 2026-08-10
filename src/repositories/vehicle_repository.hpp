#ifndef VEHICLE_REPOSITORY_HPP
#define VEHICLE_REPOSITORY_HPP

#include <memory>
#include <vector>

#include "vehicle.hpp"

class vehicle_repository {

public:

    virtual ~vehicle_repository() = default;

    virtual void save(
        const std::vector<std::unique_ptr<Vehicle>>& vehicles
    ) = 0;

    virtual std::vector<std::unique_ptr<Vehicle>>
    load() = 0;
};

#endif
