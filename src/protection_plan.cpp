#include "protection_plan.hpp"
#include <iostream>

ProtectionPlan::ProtectionPlan(
    const std::string& name,
    double monthly_fee,
    double coverage_limit
)
    : name_(name),
      monthly_fee_(monthly_fee),
      coverage_limit_(coverage_limit)
{
}

std::string ProtectionPlan::get_name() const {
    return name_;
}

double ProtectionPlan::get_monthly_fee() const {
    return monthly_fee_;
}

double ProtectionPlan::get_coverage_limit() const {
    return coverage_limit_;
}
// Calcula o custo anual do plano com base na mensalidade
double ProtectionPlan::calculate_annual_cost() const {
    return monthly_fee_ * 12;
}
// Exibe as informações do plano de proteção
void ProtectionPlan::display_plan() const {
    std::cout
        << "Plan: " << name_
        << "\nMonthly Fee: " << monthly_fee_
        << "\nCoverage: " << coverage_limit_
        << std::endl;
}