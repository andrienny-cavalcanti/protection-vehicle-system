#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

#include "car_vehicle.hpp"
#include "motorcycle.hpp"
#include "interfaces/inspectable.hpp"

#include "errors/domain_errors.hpp"

#include "generic/vehicle_registry.hpp"
#include "generic/instance_counter.hpp"
#include "generic/vehicle_algorithms.hpp"
#include "generic/vehicle_search.hpp"
#include "generic/vehicle_result.hpp"
#include "generic/vehicle_result_handler.hpp"
#include "generic/vehicle_result_printer.hpp"
#include "generic/vehicle_collections.hpp"
#include "generic/vehicle_statistics.hpp"
#include "generic/vehicle_parallel.hpp"

#include "repositories/memory_repository.hpp"
#include "repositories/json_repository.hpp"

#include "application/protection_application.hpp"


void perform_inspection(
    const Inspectable& object
) {
    object.inspect();
}


void print_separator() {

    std::cout
        << "\n"
        << "========================================"
        << "\n";
}


int main() {

    std::cout
        << "========================================\n"
        << "   PROTECTION VEHICLE SYSTEM - TP3\n"
        << "========================================\n";


    // =================================================
    // VEICULOS DO DOMINIO
    // =================================================

    std::vector<std::unique_ptr<Vehicle>> vehicles;

    vehicles.push_back(
        std::make_unique<CarVehicle>(
            "ABC-1234",
            "Volkswagen T-Cross",
            2024,
            4
        )
    );

    vehicles.push_back(
        std::make_unique<CarVehicle>(
            "DEF-5678",
            "Toyota Corolla",
            2022,
            4
        )
    );

    vehicles.push_back(
        std::make_unique<Motorcycle>(
            "XYZ-5678",
            "Honda CB 500",
            2023,
            500
        )
    );


    // =================================================
    // Q1 - PROGRAMACAO GENERICA
    // =================================================

    print_separator();

    std::cout
        << "Q1 - PROGRAMACAO GENERICA\n";


    // -------------------------------------------------
    // Q1-A - TEMPLATE REUTILIZAVEL
    // -------------------------------------------------
    //
    // O mesmo template vehicle_registry<T> e utilizado
    // com dois tipos diferentes:
    //
    // 1. CarVehicle
    // 2. Motorcycle
    //
    // Isso demonstra uma abstracao generica reutilizavel
    // para armazenar elementos de qualquer tipo T.
    //

    vehicle_registry<CarVehicle> car_registry;

    car_registry.add(
        CarVehicle(
            "GEN-0001",
            "Volkswagen T-Cross",
            2024,
            4
        )
    );

    vehicle_registry<Motorcycle> motorcycle_registry;

    motorcycle_registry.add(
        Motorcycle(
            "GEN-0002",
            "Honda CB 500",
            2023,
            500
        )
    );

    std::cout
        << "\nTemplate vehicle_registry:\n"
        << "CarVehicle registry size: "
        << car_registry.size()
        << "\n"
        << "Motorcycle registry size: "
        << motorcycle_registry.size()
        << "\n";


    // -------------------------------------------------
    // Q1-B - CRTP
    // -------------------------------------------------
    //
    // CarVehicle herda de instance_counter<CarVehicle>
    // e Motorcycle herda de instance_counter<Motorcycle>.
    //
    // O contador e estatico por tipo, sem necessidade
    // de polimorfismo virtual para essa funcionalidade.
    //

    std::cout
        << "\nCRTP instance counters:\n"
        << "CarVehicle alive: "
        << instance_counter<CarVehicle>::alive()
        << "\n"
        << "Motorcycle alive: "
        << instance_counter<Motorcycle>::alive()
        << "\n";


    // -------------------------------------------------
    // Q1-C / Q1-D - CONCEPT
    // -------------------------------------------------
    //
    // calculable_vehicle exige que o tipo possua:
    //
    // calculate_protection_value()
    //
    // retornando algo conversivel para double.
    //
    // O template calculate_total_protection_value()
    // utiliza esse Concept diretamente na assinatura.
    //

    std::vector<CarVehicle> concept_cars;

    concept_cars.emplace_back(
        "CON-0001",
        "Volkswagen T-Cross",
        2024,
        4
    );

    concept_cars.emplace_back(
        "CON-0002",
        "Toyota Corolla",
        2022,
        4
    );

    std::vector<Motorcycle> concept_motorcycles;

    concept_motorcycles.emplace_back(
        "CON-0003",
        "Honda CB 500",
        2023,
        500
    );

    const double car_total =
        calculate_total_protection_value(
            concept_cars
        );

    const double motorcycle_total =
        calculate_total_protection_value(
            concept_motorcycles
        );

    std::cout
        << "\nConcept calculation:\n"
        << "Cars total protection value: R$ "
        << car_total
        << "\n"
        << "Motorcycles total protection value: R$ "
        << motorcycle_total
        << "\n";

    /*
        Exemplo de violacao do Concept:

        std::vector<int> invalid_values{1, 2, 3};

        calculate_total_protection_value(
            invalid_values
        );

        Essa chamada nao compila porque int nao satisfaz
        o Concept calculable_vehicle.
    */


    // -------------------------------------------------
    // Q1-E - RANGES
    // -------------------------------------------------
    //
    // Pipeline com dois adaptadores encadeados:
    //
    // views::filter
    //       |
    //       v
    // views::transform
    //
    // Primeiro filtramos veiculos com valor de protecao
    // acima de zero.
    //
    // Depois transformamos cada veiculo em seu modelo.
    //

    std::vector<const Vehicle*> range_vehicles{
        vehicles[0].get(),
        vehicles[1].get(),
        vehicles[2].get()
    };


    std::cout
        << "\nRanges pipeline (filter | transform):\n";

    auto model_pipeline =
        range_vehicles
        | std::views::filter(
            [](const Vehicle* vehicle) {

                return vehicle != nullptr &&
                       vehicle->calculate_protection_value() > 0;
            }
        )
        | std::views::transform(
            [](const Vehicle* vehicle) {

                return vehicle->get_model();
            }
        );


    for (const auto& model : model_pipeline) {

        std::cout
            << "- "
            << model
            << "\n";
    }


    // -------------------------------------------------
    // Q1-E - COMPARACAO COM LACO TRADICIONAL
    // -------------------------------------------------

    std::cout
        << "\nTraditional loop equivalent:\n";

    for (const Vehicle* vehicle : range_vehicles) {

        if (
            vehicle != nullptr &&
            vehicle->calculate_protection_value() > 0
        ) {

            std::cout
                << "- "
                << vehicle->get_model()
                << "\n";
        }
    }


    // -------------------------------------------------
    // POLIMORFISMO
    // -------------------------------------------------

    std::cout
        << "\nPolymorphic vehicles:\n";

    for (const auto& vehicle : vehicles) {

        vehicle->display_info();

        std::cout
            << "--------------------\n";
    }


    // =================================================
    // Q2 - OPTIONAL
    // =================================================

    print_separator();

    std::cout
        << "Q2 - TRATAMENTO DE ERROS\n";


    std::cout
        << "\nOptional - vehicle found:\n";

    auto found =
        find_vehicle_by_plate(
            std::vector<const Vehicle*>{
                vehicles[0].get(),
                vehicles[1].get(),
                vehicles[2].get()
            },
            "ABC-1234"
        );


    if (found.has_value()) {

        (*found)->display_info();

    } else {

        std::cout
            << "Vehicle not found.\n";
    }


    std::cout
        << "\nOptional - vehicle not found:\n";

    auto not_found =
        find_vehicle_by_plate(
            std::vector<const Vehicle*>{
                vehicles[0].get(),
                vehicles[1].get(),
                vehicles[2].get()
            },
            "ZZZ-9999"
        );


    if (!not_found.has_value()) {

        std::cout
            << "No vehicle found for plate ZZZ-9999.\n";
    }


    // =================================================
    // Q2 - VARIANT + VISIT
    // =================================================

    std::cout
        << "\nVariant - successful search:\n";

    vehicle_result successful_result =
        search_vehicle(
            std::vector<const Vehicle*>{
                vehicles[0].get(),
                vehicles[1].get(),
                vehicles[2].get()
            },
            "XYZ-5678"
        );

    print_vehicle_result(successful_result);


    std::cout
        << "\nVariant - failed search:\n";

    vehicle_result failed_result =
        search_vehicle(
            std::vector<const Vehicle*>{
                vehicles[0].get(),
                vehicles[1].get(),
                vehicles[2].get()
            },
            "NOT-FOUND"
        );

    print_vehicle_result(failed_result);


    // =================================================
    // Q2 - EXCECOES
    // =================================================

    std::cout
        << "\nException hierarchy:\n";

    try {

        // Erro real de validacao: placa vazia.
        validate_vehicle_data(
            "",
            "Veiculo invalido",
            2026
        );

    } catch (const domain_error& error) {

        std::cout
            << "Caught by domain_error: "
            << error.what()
            << "\n";
    }

    try {

        // Erro real de recurso ausente: placa inexistente.
        require_vehicle_by_plate(
            std::vector<const Vehicle*>{
                vehicles[0].get(),
                vehicles[1].get(),
                vehicles[2].get()
            },
            "ZZZ-9999"
        );

    } catch (const domain_error& error) {

        std::cout
            << "Caught missing vehicle by domain_error: "
            << error.what()
            << "\n";
    }


    // =================================================
    // Q3 - MAP + SET
    // =================================================

    print_separator();

    std::cout
        << "Q3 - STL E CONCORRENCIA\n";


    std::vector<const Vehicle*> vehicle_pointers{
        vehicles[0].get(),
        vehicles[1].get(),
        vehicles[2].get()
    };


    auto index =
        build_vehicle_index(
            vehicle_pointers
        );


    std::cout
        << "\nVehicle index using std::map:\n";

    for (const auto& [plate, vehicle] : index) {

        std::cout
            << plate
            << " -> "
            << vehicle->get_model()
            << "\n";
    }


    auto plates =
        collect_vehicle_plates(
            vehicle_pointers
        );


    std::cout
        << "\nUnique plates using std::set:\n";

    for (const auto& plate : plates) {

        std::cout
            << plate
            << "\n";
    }


    // =================================================
    // Q3 - ALGORITMOS STL
    // =================================================

    auto sorted_vehicles =
        sort_by_protection_value(
            vehicle_pointers
        );


    std::cout
        << "\nVehicles sorted by protection value:\n";

    for (const Vehicle* vehicle :
         sorted_vehicles) {

        std::cout
            << vehicle->get_model()
            << " -> R$ "
            << vehicle->calculate_protection_value()
            << "\n";
    }


    const double limit = 180.0;


    const std::size_t above_limit =
        count_above_value(
            vehicle_pointers,
            limit
        );


    std::cout
        << "\nVehicles above R$ "
        << limit
        << ": "
        << above_limit
        << "\n";


    const double total_value =
        calculate_total_value(
            vehicle_pointers
        );


    std::cout
        << "Total protection value: R$ "
        << total_value
        << "\n";


    auto models =
        extract_models(
            vehicle_pointers
        );


    std::cout
        << "\nModels extracted using transform:\n";

    for (const auto& model : models) {

        std::cout
            << "- "
            << model
            << "\n";
    }


    // =================================================
    // Q3 - CONCORRENCIA
    // =================================================

    auto parallel_result =
        calculate_parallel_protection_values(
            vehicle_pointers
        );


    std::cout
        << "\nParallel calculation:\n"
        << "Processed vehicles: "
        << parallel_result.processed_count
        << "\n"
        << "Total calculated value: R$ "
        << parallel_result.total_value
        << "\n";


    // =================================================
    // INTERFACE PURA
    // =================================================

    print_separator();

    std::cout
        << "INTERFACE INSPECTABLE\n";


    CarVehicle inspection_vehicle(
        "INS-0001",
        "Toyota Corolla",
        2022,
        4
    );


    perform_inspection(
        inspection_vehicle
    );


    // =================================================
    // Q4 - MEMORY REPOSITORY
    // =================================================

    print_separator();

    std::cout
        << "Q4 - MEMORY REPOSITORY\n";


    memory_repository memory_repo;

    protection_application memory_app(
        memory_repo
    );


    memory_app.save_vehicles(
        vehicles
    );


    auto memory_vehicles =
        memory_app.load_vehicles();


    std::cout
        << "\nVehicles loaded from memory:\n";

    for (const auto& vehicle :
         memory_vehicles) {

        vehicle->display_info();

        std::cout
            << "--------------------\n";
    }


    // =================================================
    // Q4 - JSON REPOSITORY
    // =================================================

    print_separator();

    std::cout
        << "Q4 - JSON REPOSITORY\n";


    json_repository json_repo(
        "vehicles.json"
    );


    protection_application json_app(
        json_repo
    );


    json_app.save_vehicles(
        vehicles
    );


    std::cout
        << "\nVehicles saved to vehicles.json.\n";


    auto json_vehicles =
        json_app.load_vehicles();


    std::cout
        << "\nVehicles loaded from JSON:\n";

    for (const auto& vehicle :
         json_vehicles) {

        vehicle->display_info();

        std::cout
            << "--------------------\n";
    }


    // =================================================
    // FINAL
    // =================================================

    print_separator();

    std::cout
        << "TP3 DEMONSTRATION FINISHED.\n";

    std::cout
        << "========================================\n";


    return 0;
}