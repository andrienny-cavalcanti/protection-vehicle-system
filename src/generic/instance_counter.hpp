#ifndef INSTANCE_COUNTER_HPP
#define INSTANCE_COUNTER_HPP

// CRTP (Curiously Recurring Template Pattern)
//
// A classe derivada informa o próprio tipo como parâmetro:
// class CarVehicle : public instance_counter<CarVehicle>
//
// Isso permite manter um contador independente para cada tipo
// sem utilizar polimorfismo virtual.

template <typename Derived>
class instance_counter {

private:
    static inline int count_ = 0;

public:
    instance_counter() {
        ++count_;
    }

    instance_counter(const instance_counter&) {
        ++count_;
    }

    instance_counter(instance_counter&&) noexcept {
        ++count_;
    }

    ~instance_counter() {
        --count_;
    }

    static int alive() noexcept {
        return count_;
    }
};

#endif