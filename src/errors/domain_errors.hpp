#ifndef DOMAIN_ERRORS_HPP
#define DOMAIN_ERRORS_HPP

#include <stdexcept>
#include <string>

class domain_error : public std::runtime_error {
public:

    explicit domain_error(const std::string& message)
        : std::runtime_error(message)
    {
    }

    ~domain_error() override = default;
};


class invalid_vehicle_error : public domain_error {
public:

    explicit invalid_vehicle_error(const std::string& message)
        : domain_error(message)
    {
    }

    ~invalid_vehicle_error() override = default;
};


class vehicle_not_found_error : public domain_error {
public:

    explicit vehicle_not_found_error(const std::string& message)
        : domain_error(message)
    {
    }

    ~vehicle_not_found_error() override = default;
};


class invalid_contract_error : public domain_error {
public:

    explicit invalid_contract_error(const std::string& message)
        : domain_error(message)
    {
    }

    ~invalid_contract_error() override = default;
};



inline void validate_vehicle_data(
    const std::string& plate,
    const std::string& model,
    int year
) {
    if (plate.empty()) {
        throw invalid_vehicle_error(
            "Vehicle plate cannot be empty."
        );
    }

    if (model.empty()) {
        throw invalid_vehicle_error(
            "Vehicle model cannot be empty."
        );
    }

    if (year < 1886 || year > 2026) {
        throw invalid_vehicle_error(
            "Vehicle year is outside the valid range."
        );
    }
}


#endif
