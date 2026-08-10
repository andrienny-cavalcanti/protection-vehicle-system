#ifndef PROTECTION_CONTRACT_HPP
#define PROTECTION_CONTRACT_HPP

#include <memory>
#include <string>

#include "member.hpp"
#include "protection_plan.hpp"
#include "vehicle.hpp"

class ProtectionContract {

private:

    std::string contract_id_;

    bool active_;

    std::shared_ptr<Member> member_;

    std::unique_ptr<Vehicle> vehicle_;

    ProtectionPlan plan_;

public:

    ProtectionContract(
        const std::string& contract_id,
        std::shared_ptr<Member> member,
        std::unique_ptr<Vehicle> vehicle,
        const ProtectionPlan& plan
    );

    virtual ~ProtectionContract();

    void activate();

    void cancel();

    bool is_active() const;

    double calculate_monthly_payment() const;

    void display_contract() const;
};

#endif