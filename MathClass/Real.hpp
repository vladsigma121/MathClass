#pragma once
#ifndef REAL_HPP
#define REAL_HPP
#include <iostream>
#include "Integer.hpp"
#include "Rational.hpp"

class Real
{
public:
	Real();
	Real(Integer whole, Rational fractional);
	Real(double value);
	Real(const Rational& obj);
	Real(const Integer& obj);

	bool isDecimal();
	bool isEquivalent(Real obj);
	bool isNegativity();
	bool isPositivity();
	double static ToDouble(const Real& real);

	friend Real operator+(Real num1, Real num2);
	friend Real operator-(Real num1, Real num2);
	friend Real operator*(Real num1, Real num2);
	friend Real operator/(Real num1, Real num2);

	Real operator+();
	Real operator-();

	Real operator++();
	Real operator--();

	friend bool operator==(Real obj1, Real obj2);
	friend bool operator!=(Real obj1, Real obj2);
	friend bool operator>(Real obj1, Real obj2);
	friend bool operator<(Real obj1, Real obj2);
	friend bool operator>=(Real obj1, Real obj2);
	friend bool operator<=(Real obj1, Real obj2);

	friend std::ostream& operator<<(std::ostream& out, Real& num);

private:
	Integer whole_;
	Rational rational_;
};


#endif // !REAL_HPP