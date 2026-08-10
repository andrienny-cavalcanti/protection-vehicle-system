#ifndef MEMORY_REPOSITORY_HPP
#define MEMORY_REPOSITORY_HPP

#include <memory>
#include <vector>

#include "vehicle_repository.hpp"
#include "vehicle_record.hpp"

class memory_repository final
    : public vehicle_repository {

private:

    std::vector<vehicle_record> records_;

public:

    void save(
        const std::vector<std::unique_ptr<Vehicle>>& vehicles
    ) override;

    std::vector<std::unique_ptr<Vehicle>>
    load() override;
};

#endif