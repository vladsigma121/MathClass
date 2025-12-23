#include "Segment.hpp"
Segment::Segment() : p1_(new Point2d()), p2_(new Point2d()) {}
Segment::Segment(const Point2d& a, const Point2d& b) : p1_(new Point2d(a)), p2_(new Point2d(b)) {}
Segment::~Segment() {
    delete p1_;
    delete p2_;
}
Segment::Segment(const Segment& other)
    : p1_(new Point2d(*other.p1_)), p2_(new Point2d(*other.p2_)) {
}
Segment::Segment(Segment&& other) noexcept
    : p1_(other.p1_), p2_(other.p2_) {
    other.p1_ = nullptr;
    other.p2_ = nullptr;
}
Segment& Segment::operator=(const Segment& other) {
    if (this != &other) {
        *p1_ = *other.p1_;
        *p2_ = *other.p2_;
    }
    return *this;
}
Segment& Segment::operator=(Segment&& other) noexcept {
    if (this != &other) {
        delete p1_;
        delete p2_;
        p1_ = other.p1_;
        p2_ = other.p2_;
        other.p1_ = nullptr;
        other.p2_ = nullptr;
    }
    return *this;
}
const Point2d& Segment::GetPositionP1()
{
    return *p1_;
}
const Point2d& Segment::GetPositionP2()
{
    return *p2_;
}
Real Segment::length() const {
    return p1_->Distance(*p2_);
}
bool Segment::operator==(const Segment& other) const {
    return (*p1_ == *other.p1_ && *p2_ == *other.p2_) ||
        (*p1_ == *other.p2_ && *p2_ == *other.p1_);
}
bool Segment::operator!=(const Segment& other) const {
    return !(*this == other);
}
bool Segment::operator<(const Segment& other) const {
    return length() < other.length();
}

bool Segment::operator>(const Segment& other) const {
    return length() > other.length();
}