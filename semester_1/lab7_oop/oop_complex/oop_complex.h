#pragma once

#include <iostream>
#include <cmath>

class Complex {
private:
    double real;
    double imag;

public:
    Complex();
    Complex(double r, double i = 0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    double Real() const;
    void Real(double value);

    double Imag() const;
    void Imag(double value);

    double Abs() const;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double value) const;
    Complex operator-(double value) const;
    Complex operator*(double value) const;
    Complex operator/(double value) const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex& operator+=(double value);
    Complex& operator-=(double value);
    Complex& operator*=(double value);
    Complex& operator/=(double value);

    friend std::ostream& operator<<(std::ostream& out, const Complex& z);
    friend std::istream& operator>>(std::istream& in, Complex& z);

    friend Complex operator+(double value, const Complex& z);
    friend Complex operator-(double value, const Complex& z);
    friend Complex operator*(double value, const Complex& z);
    friend Complex operator/(double value, const Complex& z);
};
