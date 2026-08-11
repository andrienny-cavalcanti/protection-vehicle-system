cmake_minimum_required(VERSION 3.16)

project(protection_vehicle_system)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_THREAD_SANITIZER "Enable ThreadSanitizer for concurrency checks" OFF)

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

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(protection_vehicle_system PRIVATE -Wall -Wextra -Wpedantic)
endif()

if (ENABLE_THREAD_SANITIZER)
    target_compile_options(
        protection_vehicle_system
        PRIVATE
            -fsanitize=thread
            -fno-omit-frame-pointer
    )

    target_link_options(
        protection_vehicle_system
        PRIVATE
            -fsanitize=thread
    )
endif()

option(ENABLE_TESTS "Build Catch2 automated tests" ON)
option(ENABLE_QT "Build the optional Qt6 GUI" OFF)

if (ENABLE_TESTS)
    enable_testing()

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(
        testes
        tests/test_tp3.cpp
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
        testes
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src
            ${CMAKE_CURRENT_SOURCE_DIR}/src/interfaces
            ${CMAKE_CURRENT_SOURCE_DIR}/src/generic
            ${CMAKE_CURRENT_SOURCE_DIR}/src/errors
            ${CMAKE_CURRENT_SOURCE_DIR}/src/repositories
            ${CMAKE_CURRENT_SOURCE_DIR}/src/application
    )

    target_link_libraries(
        testes
        PRIVATE
            nlohmann_json::nlohmann_json
            Catch2::Catch2WithMain
    )

    if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(testes PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    include(Catch)
    catch_discover_tests(testes)

    if (ENABLE_THREAD_SANITIZER AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(testes PRIVATE -fsanitize=thread -fno-omit-frame-pointer)
        target_link_options(testes PRIVATE -fsanitize=thread)
    endif()
endif()

if (ENABLE_QT)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    qt_standard_project_setup()

    qt_add_executable(
        gui
        src/gui/main.cpp
        src/gui/vehicle_window.cpp
        src/gui/vehicle_window.hpp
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
        gui
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src
            ${CMAKE_CURRENT_SOURCE_DIR}/src/interfaces
            ${CMAKE_CURRENT_SOURCE_DIR}/src/generic
            ${CMAKE_CURRENT_SOURCE_DIR}/src/errors
            ${CMAKE_CURRENT_SOURCE_DIR}/src/repositories
            ${CMAKE_CURRENT_SOURCE_DIR}/src/application
    )

    target_link_libraries(
        gui
        PRIVATE
            nlohmann_json::nlohmann_json
            Qt6::Widgets
    )
endif()