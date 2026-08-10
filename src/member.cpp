#include "member.hpp"
#include <iostream>

Member::Member(
    const std::string& name,
    const std::string& cpf,
    const std::string& phone
)
    : name_(name),
      cpf_(cpf),
      phone_(phone)
{
    std::cout << "Member created: "
              << name_
              << std::endl;
}

std::string Member::get_name() const {
    return name_;
}

std::string Member::get_cpf() const {
    return cpf_;
}

std::string Member::get_phone() const {
    return phone_;
}

void Member::update_phone(const std::string& phone) {
    phone_ = phone;
}

void Member::display_info() const {
    std::cout
        << "Name: " << name_
        << "\nCPF: " << cpf_
        << "\nPhone: " << phone_
        << std::endl;
}