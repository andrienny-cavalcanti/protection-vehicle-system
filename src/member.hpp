#ifndef MEMBER_HPP
#define MEMBER_HPP

#include <string>

class Member {
private:
    std::string name_;
    std::string cpf_;
    std::string phone_;

public:
    Member(
        const std::string& name,
        const std::string& cpf,
        const std::string& phone
    );

    std::string get_name() const;
    std::string get_cpf() const;
    std::string get_phone() const;

    void update_phone(const std::string& phone);

    void display_info() const;
};

#endif