#ifndef VEHICLE_COLLECTIONS_HPP
#define VEHICLE_COLLECTIONS_HPP

#include <map>
#include <set>
#include <string>
#include <vector>

#include "vehicle.hpp"

/*
 * Índice ordenado de veículos pela placa.
 *
 * std::map foi escolhido porque permite localizar os veículos
 * através de uma chave (placa) mantendo as chaves ordenadas.
 */
using vehicle_index =
    std::map<std::string, const Vehicle*>;


/*
 * Conjunto de placas cadastradas.
 *
 * std::set garante unicidade automaticamente.
 */
using vehicle_plates =
    std::set<std::string>;


inline vehicle_index build_vehicle_index(
    const std::vector<const Vehicle*>& vehicles
) {
    vehicle_index index;

    for (const Vehicle* vehicle : vehicles) {

        if (vehicle != nullptr) {
            index.emplace(
                vehicle->get_plate(),
                vehicle
            );
        }
    }

    return index;
}


inline vehicle_plates collect_vehicle_plates(
    const std::vector<const Vehicle*>& vehicles
) {
    vehicle_plates plates;

    for (const Vehicle* vehicle : vehicles) {

        if (vehicle != nullptr) {
            plates.insert(
                vehicle->get_plate()
            );
        }
    }

    return plates;
}

#endif