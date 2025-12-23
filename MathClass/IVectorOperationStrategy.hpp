#pragma once
#include "Vector2D.hpp"

class IVectorOperationStrategy {
public:
    virtual ~IVectorOperationStrategy() = default;
    virtual Real execute(const Vector2D& a, const Vector2D& b) = 0;
};