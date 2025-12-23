#pragma once
#ifndef POINT2D_HPP
#define POINT2D_HPP

#include "Real.hpp"

#endif // !POINT2D_HPP

class Point2d
{
public:
	//????????????
	Point2d();
	Point2d(Real x, Real y);

	//??? ???
	Real GetX();
	Real GetY();
	void SetX(Real x);
	void SetY(Real y);

	//==
	bool operator==(Point2d other);

	//??????
	bool isEquls(Point2d other);
	Real Distance(Point2d other);


private:
	Real x_, y_;
};