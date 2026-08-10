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

#endif