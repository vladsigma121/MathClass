#pragma once
#ifndef SEGMENT_HPP
#define SEGMENT_HPP
#include "Point2d.hpp"
class Segment
{
public:
	Segment();
	Segment(const Point2d& a, const Point2d& b);
	Segment(const Segment& other);
	Segment(Segment&& other) noexcept;
	Segment& operator=(const Segment& other);
	Segment& operator=(Segment&& other) noexcept;
	~Segment();


	const Point2d& GetPositionP1();
	const Point2d& GetPositionP2();


	Real length() const;


	bool operator==(const Segment& other) const;
	bool operator!=(const Segment& other) const;
	bool operator<(const Segment& other) const;
	bool operator>(const Segment& other) const;


private:
	Point2d* p1_;
	Point2d* p2_;
};

#endif // !SEGMENT_HPP