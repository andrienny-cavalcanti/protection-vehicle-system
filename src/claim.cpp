#include "claim.hpp"

#include <iostream>

Claim::Claim(
    const std::string& protocol,
    const std::string& description,
    double estimated_value
)

    : protocol_(protocol),
      description_(description),
      estimated_value_(estimated_value)
{
}

bool Claim::validate_claim() const {

    return estimated_value_ > 0;
}

void Claim::display_claim() const {

    std::cout << "\n===================================" << std::endl;
    std::cout << "            CLAIM DATA             " << std::endl;
    std::cout << "===================================" << std::endl;

    std::cout
        << "Protocol        : "
        << protocol_
        << std::endl;

    std::cout
        << "Description     : "
        << description_
        << std::endl;

    std::cout
        << "Estimated Value : R$ "
        << estimated_value_
        << std::endl;

    std::cout
        << "Status          : "
        << (validate_claim() ? "VALID" : "INVALID")
        << std::endl;
}