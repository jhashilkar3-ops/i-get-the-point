#include "point.hpp"

Point::Point(double x, double y) : x(x), y(y) {}

double Point::getX() const { return x; }
double Point::getY() const { return y; }

double Point::operator-(const Point& other) const {
    double dx = other.x - x;
    double dy = other.y - y;
    return std::sqrt(dx * dx + dy * dy);
}

bool Point::operator==(const Point& other) const {
    return (x == other.x) && (y == other.y);
}

bool Point::operator!=(const Point& other) const {
    return !(*this == other);
}

Point Point::operator/(const Point& other) const {
    return Point((x + other.x) / 2.0, (y + other.y) / 2.0);
}

Point Point::operator*(int scalar) const {
    return Point(x * scalar, y * scalar);
}

Point Point::operator*(float scalar) const {
    return Point(x * scalar, y * scalar);
}

Point Point::operator*(double scalar) const {
    return Point(x * scalar, y * scalar);
}

double Point::operator[](char axis) const {
    if (axis == 'x' || axis == 'X') return x;
    if (axis == 'y' || axis == 'Y') return y;
    throw std::invalid_argument("operator[]: axis must be 'x' or 'y'");
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}
