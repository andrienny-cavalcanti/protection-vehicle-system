#ifndef INSPECTABLE_HPP
#define INSPECTABLE_HPP

class Inspectable {
public:
    virtual void inspect() const = 0;

    virtual ~Inspectable() = default;
};

#endif