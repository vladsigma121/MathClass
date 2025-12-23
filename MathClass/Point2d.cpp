#include "Point2d.hpp"
Point2d::Point2d() : Point2d(Real(Rational(0)), Real(Rational(0))) {};
Point2d::Point2d(Real x, Real y)
{
	x_ = x;
	y_ = y;

}
Real Point2d::GetX()
{
	return x_;
}
Real Point2d::GetY()
{
	return y_;
}


void Point2d::SetX(Real x)
{
	x_ = x;
}
void Point2d::SetY(Real y)
{
	y_ = y;
}


bool Point2d::operator==(Point2d other)
{
	if (this->GetX() == other.GetX() && this->GetY() == other.GetY())
	{
		return true;
	}
	return false;
}
bool Point2d::isEquls(Point2d other)
{
	if (this->GetX() == other.GetX() && this->GetY() == other.GetY())
	{
		return true;
	}
	return false;
}
Real Point2d::Distance(Point2d other)
{
	Real dx = other.GetX() - this->GetX();
	Real dy = other.GetY() - this->GetY();
	Real a = dx * dx;
	Real b = dy * dy;
	Real c = a + b;
	Real res = Real(sqrt(Real::ToDouble(c)));
	return res;
}