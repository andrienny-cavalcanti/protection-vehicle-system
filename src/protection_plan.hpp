#ifndef PROTECTION_PLAN_HPP
#define PROTECTION_PLAN_HPP

#include <string>

class ProtectionPlan {
private:
    std::string name_;
    double monthly_fee_;
    double coverage_limit_;

public:
    ProtectionPlan(
        const std::string& name,
        double monthly_fee,
        double coverage_limit
    );

    std::string get_name() const;
    double get_monthly_fee() const;
    double get_coverage_limit() const;

    double calculate_annual_cost() const;

    void display_plan() const;
};

#endif