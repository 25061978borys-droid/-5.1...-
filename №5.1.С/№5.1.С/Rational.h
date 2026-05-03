#pragma once
#include <iostream>
#include <string>
#include <stdexcept>

// Класи винятків
class RationalException : public std::runtime_error {
public:
    RationalException(const std::string& msg) : std::runtime_error(msg) {}
};

class CustomException {
    std::string msg;
public:
    CustomException(std::string m) : msg(m) {}
    std::string what() const { return msg; }
};


class RationalBase {
protected:
    int a, b;
    void Reduce();
    static int GCD(int x, int y);

public:
    RationalBase();
    RationalBase(int n, int d) throw(RationalException);
    RationalBase(const RationalBase& other);
    RationalBase(std::string literal) throw(RationalException);

    bool Init(int n, int d);
    void Display() const;
    std::string toString() const;

    void SetB(int value) throw(std::invalid_argument);
    int GetA() const { return a; }
    int GetB() const { return b; }

    friend std::ostream& operator<<(std::ostream& out, const RationalBase& r);
    friend std::istream& operator>>(std::istream& in, RationalBase& r);
};


class RationalPublic : public RationalBase {
public:
    using RationalBase::RationalBase; // успадкування конструкторів

    RationalPublic& operator=(const RationalPublic& other);
    RationalPublic& operator++();  
    RationalPublic operator++(int);

    friend RationalPublic add(const RationalPublic& r1, const RationalPublic& r2);
    friend RationalPublic div(const RationalPublic& r1, const RationalPublic& r2) throw(CustomException*);
};