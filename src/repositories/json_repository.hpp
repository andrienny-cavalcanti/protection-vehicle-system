#ifndef JSON_REPOSITORY_HPP
#define JSON_REPOSITORY_HPP

#include <filesystem>
#include <string>
#include <vector>

#include "vehicle_repository.hpp"

class json_repository final
    : public vehicle_repository {

private:

    std::filesystem::path file_path_;

public:

    explicit json_repository(
        std::filesystem::path file_path
    );

    void save(
        const std::vector<std::unique_ptr<Vehicle>>& vehicles
    ) override;

    std::vector<std::unique_ptr<Vehicle>>
    load() override;
};

#endif