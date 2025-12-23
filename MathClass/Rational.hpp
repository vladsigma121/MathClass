#pragma once
#include "Integer.hpp"
#include <string>

class Rational
{
public:
	Rational();
	Rational(Integer num, Integer deNum);
	Rational(Integer number);

	void SetSign(const bool sign);

	void SetNum(const Integer units);

	void SetDeNum(const Integer units);


	bool GetSign()const;

	Integer GetNum()const;

	Integer GetDeNum()const;


	bool isPlus();

	bool isMinus();

	bool isProper() const;

	bool isNotProper() const;

	bool isSame(const Rational& other) const;

	Rational recRational();
	Rational simplification();
	Integer CountUnits() const;


	friend Rational operator+(const Rational& a, const Rational& b);
	friend Rational operator-(const Rational& a, const Rational& b);
	friend Rational operator/(const Rational& a, const Rational& b);
	friend Rational operator*(const Rational& a, const Rational& b);


	bool operator==(Rational& other) const;

	bool operator<=(Rational& other) const;

	bool operator>=(Rational& other) const;

	bool operator<(Rational& other) const;

	bool operator>(Rational& other) const;

	bool operator!=(Rational& other) const;

	Rational& operator+=(const Rational& other);

	Rational& operator-=(const Rational& other);

	Rational& operator*=(const Rational& other);

	Rational& operator/=(const Rational& other);

	Rational operator++(int);


	Rational operator--(int);



	Rational operator++();


	Rational operator--();


	Rational operator+();
	Rational operator-();

	friend std::ostream& operator<<(std::ostream& out, const Rational& obj);;


private:
	Integer num_;
	Integer denum_;
};