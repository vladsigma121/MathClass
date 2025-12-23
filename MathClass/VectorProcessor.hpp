#pragma once
#include "IVectorOperationStrategy.hpp"
#include <memory>

class VectorProcessor {
private:
    std::unique_ptr<IVectorOperationStrategy> strategy_;

public:
    explicit VectorProcessor(std::unique_ptr<IVectorOperationStrategy> strategy)
        : strategy_(std::move(strategy)) {
    }

    void setStrategy(std::unique_ptr<IVectorOperationStrategy> strategy) {
        strategy_ = std::move(strategy);
    }

    Real process(const Vector2D& a, const Vector2D& b) const {
        if (!strategy_) {
            throw std::runtime_error("Strategy not set");
        }
        return strategy_->execute(a, b);
    }
};