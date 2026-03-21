#ifndef POINT_H
#define POINT_H

#include <iostream>
#include <cmath>
#include <stdexcept>

class Point {
private:
    double x;
    double y;

public:

    Point(double x = 0.0, double y = 0.0);

    double getX() const;
    double getY() const;

    double operator-(const Point& other) const;
    bool   operator==(const Point& other) const;
    bool   operator!=(const Point& other) const;
    Point  operator/(const Point& other) const;

    Point operator*(int scalar) const;
    Point operator*(float scalar) const;
    Point operator*(double scalar) const;

    double operator[](char axis) const;

    friend std::ostream& operator<<(std::ostream& os, const Point& p);
};

#endif
