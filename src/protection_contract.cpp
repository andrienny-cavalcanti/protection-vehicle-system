#include "protection_contract.hpp"

#include <iostream>

ProtectionContract::ProtectionContract(
    const std::string& contract_id,
    std::shared_ptr<Member> member,
    std::unique_ptr<Vehicle> vehicle,
    const ProtectionPlan& plan
)

    : contract_id_(contract_id),
      active_(false),
      member_(std::move(member)),
      vehicle_(std::move(vehicle)),
      plan_(plan)
{

    std::cout
        << "Protection Contract created: "
        << contract_id_
        << std::endl;
}

ProtectionContract::~ProtectionContract() {

    std::cout
        << "~ProtectionContract destroyed: "
        << contract_id_
        << std::endl;
}

void ProtectionContract::activate() {

    active_ = true;
}

void ProtectionContract::cancel() {

    active_ = false;
}

bool ProtectionContract::is_active() const {

    return active_;
}

double ProtectionContract::calculate_monthly_payment() const {

    return plan_.get_monthly_fee();
}

void ProtectionContract::display_contract() const {

    std::cout << "\n===================================" << std::endl;
    std::cout << "      PROTECTION CONTRACT" << std::endl;
    std::cout << "===================================" << std::endl;

    std::cout
        << "Contract ID : "
        << contract_id_
        << std::endl;

    std::cout
        << "Member      : "
        << member_->get_name()
        << std::endl;

    std::cout
        << "Status      : "
        << (active_ ? "ACTIVE" : "INACTIVE")
        << std::endl;

    std::cout
        << "Monthly Fee : R$ "
        << calculate_monthly_payment()
        << std::endl;

    std::cout << "\nVehicle Information\n";

    vehicle_->display_info();

    std::cout
        << "\nProtection Value : R$ "
        << vehicle_->calculate_protection_value()
        << std::endl;
}