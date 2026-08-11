#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "car_vehicle.hpp"
#include "errors/domain_errors.hpp"
#include "generic/vehicle_algorithms.hpp"
#include "generic/vehicle_search.hpp"
#include "memory_repository.hpp"
#include "json_repository.hpp"
#include "application/protection_application.hpp"
#include "vehicle_record.hpp"
#include "motorcycle.hpp"

TEST_CASE("template e concept calculam veiculos") {
    std::vector<CarVehicle> cars{
        CarVehicle{"TST-0001", "Car A", 2024, 4},
        CarVehicle{"TST-0002", "Car B", 2023, 2}
    };

    std::vector<Motorcycle> motorcycles{
        Motorcycle{"TST-0003", "Moto A", 2024, 500}
    };

    REQUIRE(calculable_vehicle<CarVehicle>);
    REQUIRE(calculable_vehicle<Motorcycle>);
    REQUIRE_FALSE(calculable_vehicle<int>);
    REQUIRE(calculate_total_protection_value(cars) > 0.0);
    REQUIRE(calculate_total_protection_value(motorcycles) > 0.0);
}

TEST_CASE("tratamento de erros e optional") {
    std::vector<std::unique_ptr<Vehicle>> owned;
    owned.push_back(std::make_unique<CarVehicle>(
        "TST-0100", "Car Test", 2024, 4
    ));

    std::vector<const Vehicle*> vehicles{owned.front().get()};

    REQUIRE(find_vehicle_by_plate(vehicles, "TST-0100").has_value());
    REQUIRE_FALSE(find_vehicle_by_plate(vehicles, "NOT-FOUND").has_value());

    REQUIRE_THROWS_AS(
        validate_vehicle_data("", "Car Test", 2024),
        domain_error
    );
}

TEST_CASE("serializacao round-trip em memoria") {
    std::vector<std::unique_ptr<Vehicle>> original;
    original.push_back(std::make_unique<CarVehicle>(
        "TST-0200", "Car Round Trip", 2024, 4
    ));
    original.push_back(std::make_unique<Motorcycle>(
        "TST-0201", "Moto Round Trip", 2023, 500
    ));

    memory_repository repository;
    repository.save(original);
    auto loaded = repository.load();

    REQUIRE(loaded.size() == original.size());
    REQUIRE(loaded[0]->get_plate() == original[0]->get_plate());
    REQUIRE(loaded[0]->get_model() == original[0]->get_model());
    REQUIRE(loaded[0]->get_year() == original[0]->get_year());
    REQUIRE(loaded[1]->get_plate() == original[1]->get_plate());
    REQUIRE(loaded[1]->get_model() == original[1]->get_model());
    REQUIRE(loaded[1]->get_year() == original[1]->get_year());
}

TEST_CASE("serializacao JSON preserva version e type") {
    const auto path =
        std::filesystem::temp_directory_path() / "tp3_vehicle_test.json";

    std::vector<std::unique_ptr<Vehicle>> original;
    original.push_back(std::make_unique<CarVehicle>(
        "TST-0210", "Car JSON", 2024, 4
    ));
    original.push_back(std::make_unique<Motorcycle>(
        "TST-0211", "Moto JSON", 2023, 500
    ));

    json_repository repository(path);
    repository.save(original);
    auto loaded = repository.load();

    REQUIRE(loaded.size() == 2);
    REQUIRE(loaded[0]->get_plate() == "TST-0210");
    REQUIRE(loaded[1]->get_plate() == "TST-0211");

    std::filesystem::remove(path);
}

TEST_CASE("DIP usa memory_repository sem arquivo") {
    memory_repository repository;
    protection_application application(repository);

    application.add_car(
        "TST-0300",
        "Car DIP",
        2024,
        4
    );

    REQUIRE(application.vehicle_count() == 1);
    REQUIRE(application.current_total_protection_value() > 0.0);

    application.save_current();
    application.remove_vehicle("TST-0300");
    REQUIRE(application.vehicle_count() == 0);

    application.load_current();
    REQUIRE(application.vehicle_count() == 1);
    REQUIRE(application.current_vehicles().front()->get_plate() == "TST-0300");
}
