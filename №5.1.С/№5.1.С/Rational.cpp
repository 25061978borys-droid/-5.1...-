#include "Rational.h"
#include <cmath>
#include <numeric>

// --- Πεΰλ³ηΰφ³ÿ RationalBase ---

int RationalBase::GCD(int x, int y) {
    x = std::abs(x); y = std::abs(y);
    while (y) { x %= y; std::swap(x, y); }
    return x;
}

void RationalBase::Reduce() {
    if (b == 0) return;
    int common = GCD(a, b);
    a /= common; b /= common;
    if (b < 0) { a = -a; b = -b; }
}

RationalBase::RationalBase() : a(0), b(1) {}

RationalBase::RationalBase(int n, int d) throw(RationalException) {
    if (d == 0) throw RationalException("Denominator is zero");
    a = n; b = d;
    Reduce();
}

RationalBase::RationalBase(const RationalBase& other) : a(other.a), b(other.b) {}

RationalBase::RationalBase(std::string literal) throw(RationalException) {
    size_t pos = literal.find('/');
    if (pos == std::string::npos) throw RationalException("Invalid string format");
    a = std::stoi(literal.substr(0, pos));
    b = std::stoi(literal.substr(pos + 1));
    if (b == 0) throw RationalException("Zero denominator in string");
    Reduce();
}

bool RationalBase::Init(int n, int d) {
    if (d == 0) return false;
    a = n; b = d;
    Reduce();
    return true;
}

void RationalBase::Display() const {
    std::cout << toString() << std::endl;
}

std::string RationalBase::toString() const {
    return std::to_string(a) + " / " + std::to_string(b);
}

void RationalBase::SetB(int value) throw(std::invalid_argument) {
    if (value == 0) throw std::invalid_argument("Zero denominator");
    b = value;
    Reduce();
}

std::ostream& operator<<(std::ostream& out, const RationalBase& r) {
    out << r.toString();
    return out;
}

std::istream& operator>>(std::istream& in, RationalBase& r) {
    int n, d;
    in >> n >> d;
    if (!r.Init(n, d)) throw RationalException("Input error: zero denominator");
    return in;
}



RationalPublic& RationalPublic::operator=(const RationalPublic& other) {
    a = other.a; b = other.b;
    return *this;
}

RationalPublic& RationalPublic::operator++() {
    a++; 
    return *this;
}

RationalPublic RationalPublic::operator++(int) {
    RationalPublic tmp(*this);
    b++; 
    Reduce();
    return tmp;
}

RationalPublic add(const RationalPublic& r1, const RationalPublic& r2) {
    return RationalPublic(r1.a * r2.b + r2.a * r1.b, r1.b * r2.b);
}

RationalPublic div(const RationalPublic& r1, const RationalPublic& r2) throw(CustomException*) {
    if (r2.a == 0) throw new CustomException("Division by zero (zero numerator)");
    return RationalPublic(r1.a * r2.b, r1.b * r2.a);
}