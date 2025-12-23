#pragma once
#include "IVectorOperationStrategy.hpp"

class DotProductStrategy : public IVectorOperationStrategy {
public:
    Real execute(const Vector2D& a, const Vector2D& b) override {
        return a.GetX() * b.GetX() + a.GetY() * b.GetY();
    }
};