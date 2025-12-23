#pragma once
#include "IVectorOperationStrategy.hpp"

class CrossProductStrategy : public IVectorOperationStrategy {
public:
    Real execute(const Vector2D& a, const Vector2D& b) override {
        return a.GetX() * b.GetY() - a.GetY() * b.GetX();
    }
};