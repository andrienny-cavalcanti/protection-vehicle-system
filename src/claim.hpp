#ifndef CLAIM_HPP
#define CLAIM_HPP

#include <string>

class Claim {

private:

    std::string protocol_;
    std::string description_;
    double estimated_value_;

public:

    Claim(
        const std::string& protocol,
        const std::string& description,
        double estimated_value
    );

    bool validate_claim() const;

    void display_claim() const;
};

#endif