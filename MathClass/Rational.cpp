#include "Rational.hpp"

Rational::Rational() :Rational(Integer(0), Integer(1)) {};
Rational::Rational(Integer num, Integer deNum) : num_(num), denum_(deNum)
{

	if (deNum < 1)
	{
		throw std::invalid_argument("Çíàìåíàòåëü íå ìîæåò áûòü ìåíüøå íóëÿ");
	}
	if (deNum < 0) {
		num_ = -num_;
		denum_ = -deNum;
	}

}


Rational::Rational(Integer number)
{
	if (number < 0)
	{
		num_ = Integer(-static_cast<Integer>(number));
		denum_ = static_cast<Integer>(1);
	}
	else
	{

		num_ = number;
		denum_ = static_cast<Integer>(1);
	}
}
void Rational::SetSign(const bool sign)
{
	num_.SetSign(sign);
}
void Rational::SetNum(const Integer num)
{
	num_ = num;
}
void Rational::SetDeNum(const Integer denum)
{
	denum_ = denum;
}

bool Rational::GetSign()const
{
	return num_.GetSign();
}

Integer Rational::GetNum()const
{
	return num_;
}

Integer Rational::GetDeNum()const
{
	return denum_;
}

bool Rational::isProper() const
{
	return num_ < denum_;
}

bool Rational::isNotProper() const
{
	return num_ > denum_;
}

bool Rational::isPlus()
{
	return num_.GetSign() == false;
}

bool Rational::isMinus()
{
	return num_.GetSign() == true;
}


bool Rational::isSame(const Rational& other) const
{
	return this == &other;
}

Rational Rational::recRational()
{
	Integer temp{ num_ };
	num_ = denum_;
	denum_ = temp;
	return *this;
}
Rational Rational::simplification()
{
	int NOD = num_.NOD(denum_);
	num_ = num_ / NOD;
	denum_ = denum_ / NOD;
	return *this;
}
Integer Rational::CountUnits() const
{
	Integer units = num_ / denum_;
	return units;
}

Rational operator+(const Rational& a, const Rational& b)
{
	Integer NOK = a.denum_.NOK(b.denum_);
	Integer multiA, multiB;
	multiA = NOK / a.denum_;
	multiB = NOK / b.denum_;
	Integer num = a.num_ * multiA + b.num_ * multiB;
	Rational result{ num, NOK };
	return result;
}
Rational operator-(const Rational& a, const Rational& b)
{
	Integer NOK = a.denum_.NOK(b.denum_);
	Integer multiA = NOK / a.denum_;
	Integer multiB = NOK / b.denum_;
	Integer num = a.num_ * multiA - b.num_ * multiB;
	Rational result{ num, NOK };
	return result;
}
Rational operator*(const Rational& a, const Rational& b) {
	// Óìíîæàåì ÷èñëèòåëè è çíàìåíàòåëè
	Integer new_num = a.num_ * b.num_;
	Integer new_den = a.denum_ * b.denum_;

	// Íîðìàëèçàöèÿ çíàêîâ
	if (new_den < 0) {
		new_num = -new_num;
		new_den = -new_den;
	}

	return Rational(new_num, new_den);
}
Rational operator/(const Rational& a, const Rational& b) {
	// Ïðîâåðêà äåëåíèÿ íà íîëü
	if (b.num_ == 0) {
		throw std::runtime_error("Division by zero in Rational");
	}

	// Óìíîæåíèå ñ êîíòðîëåì çíàêîâ
	Integer new_num = a.num_ * b.denum_;
	Integer new_den = a.denum_ * b.num_;

	// Íîðìàëèçàöèÿ çíàêîâ
	if (new_den < 0) {
		new_num = -new_num;
		new_den = -new_den;
	}

	return Rational(new_num, new_den);
}
bool Rational::operator==(Rational& other) const
{
	if (num_.GetSign() == other.num_.GetSign())
	{
		return num_ == other.num_ && denum_ == other.denum_;
	}
	return false;

}

bool Rational::operator!=(Rational& other) const
{
	if (num_.GetSign() == other.num_.GetSign())
	{
		if (num_ != other.num_ && denum_ != other.denum_)
		{
			return true;
		}
		else if (num_ == other.num_ && denum_ != other.denum_)
		{
			return true;
		}
		else if (num_ != other.num_ && denum_ == other.denum_)
		{
			return true;
		}
	}
	return false;
}

bool Rational::operator<(Rational& other) const
{
	Integer num1;
	Integer num2;
	if (num_.GetSign() == other.num_.GetSign())
	{
		num1 = num_ * other.denum_;
		num2 = denum_ * other.num_;
		return num1 < num2;
	}
	else if (num_.GetSign() < other.num_.GetSign())
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Rational::operator>(Rational& other) const
{
	Integer num1;
	Integer num2;
	if (num_.GetSign() == other.num_.GetSign())
	{
		num1 = num_ * other.denum_;
		num2 = denum_ * other.num_;
		return num1 > num2;
	}
	else if (num_.GetSign() > other.num_.GetSign())
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Rational::operator<=(Rational& other) const
{
	Integer num1;
	Integer num2;
	if (num_.GetSign() == other.num_.GetSign())
	{
		num1 = num_ * other.denum_;
		num2 = denum_ * other.num_;
		return num1 <= num2;
	}
	else if (num_.GetSign() < other.num_.GetSign())
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Rational::operator>=(Rational& other) const
{
	Integer num1;
	Integer num2;
	if (num_.GetSign() == other.num_.GetSign())
	{
		num1 = num_ * other.denum_;
		num2 = denum_ * other.num_;
		return num1 >= num2;
	}
	else if (num_.GetSign() > other.num_.GetSign())
	{
		return true;
	}
	else
	{
		return false;
	}
}
Rational& Rational::operator+=(const Rational& other)
{
	*this = *this + other;
	return *this;
}
Rational& Rational::operator-=(const Rational& other)
{
	*this = *this - other;
	return *this;
}
Rational& Rational::operator/=(const Rational& other)
{
	*this = *this / other;
	return *this;
}
Rational& Rational::operator*=(const Rational& other)
{
	*this = *this * other;
	return *this;
}
Rational Rational::operator++()
{
	*this += Rational(1);
	return *this;
}
Rational Rational::operator--()
{
	*this -= Rational(1);
	return *this;
}
Rational Rational::operator++(int)
{
	Rational res = Rational(num_, denum_);
	++*this;
	return res;
}
Rational Rational::operator--(int)
{
	Rational res = Rational(num_, denum_);
	--*this;
	return res;
}

Rational Rational::operator+()
{
	return *this;
}
Rational Rational::operator-()
{
	Rational result{ *this };
	result.num_.SetSign(!result.num_.GetSign());

	return result;
}

std::ostream& operator<<(std::ostream& out, const Rational& obj)
{
	if (obj.num_.GetSign() == true)
	{
		return out << obj.num_ << "/" << obj.denum_;
	}
	else
	{
		return out << obj.num_ << "/" << obj.denum_;
	}
}