cmake_minimum_required(VERSION 3.16)

project(protection_vehicle_system)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(nlohmann_json)

add_executable(
    protection_vehicle_system

    src/main.cpp

    src/member.cpp
    src/vehicle.cpp
    src/car_vehicle.cpp
    src/motorcycle.cpp

    src/protection_plan.cpp
    src/protection_contract.cpp
    src/claim.cpp

    src/repositories/memory_repository.cpp
    src/repositories/json_repository.cpp

    src/application/protection_application.cpp
)

target_include_directories(
    protection_vehicle_system
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/interfaces
        ${CMAKE_CURRENT_SOURCE_DIR}/src/generic
        ${CMAKE_CURRENT_SOURCE_DIR}/src/errors
        ${CMAKE_CURRENT_SOURCE_DIR}/src/repositories
        ${CMAKE_CURRENT_SOURCE_DIR}/src/application
)

target_link_libraries(
    protection_vehicle_system
    PRIVATE
        nlohmann_json::nlohmann_json
)