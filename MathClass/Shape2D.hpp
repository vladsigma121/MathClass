#ifndef SHAPE_HPP
#define SHAPE_HPP
#include "Point2d.hpp"


class Shape2D {
public:
	Shape2D(int amountOfPoints);

	~Shape2D();


	void Clear();

	void AddNewPoint(Point2d point);


private:
	Point2d* shape_;
	Integer amountOfPoints_;

};

#endif // !SHAPE_HPP