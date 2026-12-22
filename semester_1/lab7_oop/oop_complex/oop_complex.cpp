#include "oop_complex.h"
#include <stdexcept>

Complex::Complex() {
    real = 0;
    imag = 0;
}

Complex::Complex(double r, double i) {
    real = r;
    imag = i;
}

Complex::Complex(const Complex& other) {
    real = other.real;
    imag = other.imag;
}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        real = other.real;
        imag = other.imag;
    }

    return *this;
}

double Complex::Real() const {
    return real;
}

void Complex::Real(double value) {
    real = value;
}

double Complex::Imag() const {
    return imag;
}

void Complex::Imag(double value) {
    imag = value;
}

double Complex::Abs() const {
    return std::sqrt(real * real + imag * imag);
}

bool Complex::operator==(const Complex& other) const {
    return real == other.real && imag == other.imag;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-real, -imag);
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(real + other.real, imag + other.imag);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(real - other.real, imag - other.imag);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(
        real * other.real - imag * other.imag,
        real * other.imag + imag * other.real
    );
}

Complex Complex::operator/(const Complex& other) const {
    double denominator =
        other.real * other.real + other.imag * other.imag;

    if (denominator == 0) {
        throw std::domain_error("Division by zero");
    }

    return Complex(
        (real * other.real + imag * other.imag) / denominator,
        (imag * other.real - real * other.imag) / denominator
    );
}

Complex Complex::operator+(double value) const {
    return Complex(real + value, imag);
}

Complex Complex::operator-(double value) const {
    return Complex(real - value, imag);
}

Complex Complex::operator*(double value) const {
    return Complex(real * value, imag * value);
}

Complex Complex::operator/(double value) const {
    if (value == 0) {
        throw std::domain_error("Division by zero");
    }

    return Complex(real / value, imag / value);
}

Complex& Complex::operator+=(const Complex& other) {
    real += other.real;
    imag += other.imag;

    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real -= other.real;
    imag -= other.imag;

    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double r = real * other.real - imag * other.imag;
    double i = real * other.imag + imag * other.real;

    real = r;
    imag = i;

    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    *this = *this / other;

    return *this;
}

Complex& Complex::operator+=(double value) {
    real += value;

    return *this;
}

Complex& Complex::operator-=(double value) {
    real -= value;

    return *this;
}

Complex& Complex::operator*=(double value) {
    real *= value;
    imag *= value;

    return *this;
}

Complex& Complex::operator/=(double value) {
    if (value == 0) {
        throw std::domain_error("Division by zero");
    }

    real /= value;
    imag /= value;

    return *this;
}

std::ostream& operator<<(std::ostream& out, const Complex& z) {
    out << z.real << " " << z.imag;

    return out;
}

std::istream& operator>>(std::istream& in, Complex& z) {
    in >> z.real >> z.imag;

    return in;
}

Complex operator+(double value, const Complex& z) {
    return Complex(value + z.real, z.imag);
}

Complex operator-(double value, const Complex& z) {
    return Complex(value - z.real, -z.imag);
}

Complex operator*(double value, const Complex& z) {
    return Complex(value * z.real, value * z.imag);
}

Complex operator/(double value, const Complex& z) {
    return Complex(value, 0) / z;
}
