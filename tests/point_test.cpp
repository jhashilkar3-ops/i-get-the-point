#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include <catch2/catch_all.hpp>
#include "../src/point.hpp"
#include <sstream>
static constexpr double EPS = 1e-5;

TEST_CASE("Point constructor stores coordinates", "[constructor]") {
    SECTION("Positive coordinates") {
        Point p(3.2, 9.8);
        CHECK(p.getX() == Catch::Approx(3.2));
        CHECK(p.getY() == Catch::Approx(9.8));
    }
    SECTION("Default constructor initialises to origin") {
        Point p;
        CHECK(p.getX() == Catch::Approx(0.0));
        CHECK(p.getY() == Catch::Approx(0.0));
    }
    SECTION("Negative coordinates") {
        Point p(-7.0, -3.5);
        CHECK(p.getX() == Catch::Approx(-7.0));
        CHECK(p.getY() == Catch::Approx(-3.5));
    }
    SECTION("Zero coordinates") {
        Point p(0.0, 0.0);
        CHECK(p.getX() == Catch::Approx(0.0));
        CHECK(p.getY() == Catch::Approx(0.0));
    }
}

TEST_CASE("operator- computes Euclidean distance", "[distance]") {
    SECTION("Known values from problem statement") {
        Point p1(3.2, 9.8), p2(5.5, -1.2);
        CHECK((p1 - p2) == Catch::Approx(11.23788).epsilon(EPS));
    }
    SECTION("Distance is symmetric") {
        Point p1(3.2, 9.8), p2(5.5, -1.2);
        CHECK((p1 - p2) == Catch::Approx(p2 - p1));
    }
    SECTION("Distance from a point to itself is zero") {
        Point p(3.2, 9.8);
        CHECK((p - p) == Catch::Approx(0.0));
    }
    SECTION("Classic 3-4-5 right triangle") {
        CHECK((Point(0.0, 0.0) - Point(3.0, 4.0)) == Catch::Approx(5.0));
    }
    SECTION("Horizontal distance") {
        CHECK((Point(1.0, 2.0) - Point(4.0, 2.0)) == Catch::Approx(3.0));
    }
    SECTION("Vertical distance") {
        CHECK((Point(2.0, 1.0) - Point(2.0, 6.0)) == Catch::Approx(5.0));
    }
    SECTION("Distance involving negative coordinates") {
        CHECK((Point(-3.0, -4.0) - Point(0.0, 0.0)) == Catch::Approx(5.0));
    }
}

TEST_CASE("operator== detects equal and unequal points", "[equality]") {
    SECTION("Identical points are equal") {
        CHECK(Point(3.2, 9.8) == Point(3.2, 9.8));
    }
    SECTION("Different points are not equal") {
        CHECK_FALSE(Point(3.2, 9.8) == Point(5.5, -1.2));
    }
    SECTION("Same x, different y") {
        CHECK_FALSE(Point(1.0, 2.0) == Point(1.0, 3.0));
    }
    SECTION("Different x, same y") {
        CHECK_FALSE(Point(1.0, 2.0) == Point(2.0, 2.0));
    }
    SECTION("Both at origin") {
        CHECK(Point(0.0, 0.0) == Point(0.0, 0.0));
    }
    SECTION("Negative coordinates equal") {
        CHECK(Point(-3.0, -4.0) == Point(-3.0, -4.0));
    }
    SECTION("Negative not equal to positive mirror") {
        CHECK_FALSE(Point(-3.0, -4.0) == Point(3.0, 4.0));
    }
}

TEST_CASE("operator!= is consistent with operator==", "[inequality]") {
    SECTION("Identical points: != is false") {
        CHECK_FALSE(Point(3.2, 9.8) != Point(3.2, 9.8));
    }
    SECTION("Different points: != is true") {
        CHECK(Point(3.2, 9.8) != Point(5.5, -1.2));
    }
    SECTION("== and != are always opposite for equal points") {
        Point a(1.0, 2.0), b(1.0, 2.0);
        CHECK((a == b) != (a != b));
    }
    SECTION("== and != are always opposite for unequal points") {
        Point a(1.0, 2.0), b(3.0, 4.0);
        CHECK((a == b) != (a != b));
    }
}

TEST_CASE("operator/ computes the midpoint", "[midpoint]") {
    SECTION("Known values from problem statement") {
        Point mid = Point(3.2, 9.8) / Point(5.5, -1.2);
        CHECK(mid.getX() == Catch::Approx(4.35));
        CHECK(mid.getY() == Catch::Approx(4.3));
    }
    SECTION("Midpoint of a point with itself is that point") {
        Point p(3.2, 9.8);
        Point mid = p / p;
        CHECK(mid.getX() == Catch::Approx(p.getX()));
        CHECK(mid.getY() == Catch::Approx(p.getY()));
    }
    SECTION("Midpoint is symmetric") {
        Point p1(3.2, 9.8), p2(5.5, -1.2);
        Point m1 = p1 / p2, m2 = p2 / p1;
        CHECK(m1.getX() == Catch::Approx(m2.getX()));
        CHECK(m1.getY() == Catch::Approx(m2.getY()));
    }
    SECTION("Midpoint of origin and (4,6) is (2,3)") {
        Point mid = Point(0.0, 0.0) / Point(4.0, 6.0);
        CHECK(mid.getX() == Catch::Approx(2.0));
        CHECK(mid.getY() == Catch::Approx(3.0));
    }
    SECTION("Midpoint of mirror points is origin") {
        Point mid = Point(-4.0, -6.0) / Point(4.0, 6.0);
        CHECK(mid.getX() == Catch::Approx(0.0));
        CHECK(mid.getY() == Catch::Approx(0.0));
    }
}

TEST_CASE("operator<< streams a point in (x, y) format", "[stream]") {
    SECTION("Output starts with '(' and ends with ')'") {
        std::ostringstream oss;
        oss << Point(4.35, 4.3);
        std::string s = oss.str();
        CHECK(s.front() == '(');
        CHECK(s.back()  == ')');
    }
    SECTION("Output contains a comma") {
        std::ostringstream oss;
        oss << Point(4.35, 4.3);
        CHECK(oss.str().find(',') != std::string::npos);
    }
    SECTION("Chained streaming produces two open-parens") {
        std::ostringstream oss;
        oss << Point(1.0, 2.0) << " " << Point(3.0, 4.0);
        // Store str() ONCE — two calls return separate temporaries whose
        // iterators must never be mixed (undefined behaviour).
        std::string s = oss.str();
        long opens = std::count(s.begin(), s.end(), '(');
        CHECK(opens == 2L);
    }
    SECTION("operator<< returns the stream (enables chaining)") {
        std::ostringstream oss;
        oss << Point(1.0, 2.0) << Point(3.0, 4.0);
        CHECK_FALSE(oss.str().empty());
    }
}

TEST_CASE("operator* scales a point by a constant", "[multiply]") {
    Point p(3.2, 9.8);

    SECTION("Integer scalar 2") {
        Point r = p * 2;
        CHECK(r.getX() == Catch::Approx(6.4));
        CHECK(r.getY() == Catch::Approx(19.6));
    }
    SECTION("Double scalar 2.0") {
        Point r = p * 2.0;
        CHECK(r.getX() == Catch::Approx(6.4));
        CHECK(r.getY() == Catch::Approx(19.6));
    }
    SECTION("Negative integer scalar -3") {
        Point r = p * -3;
        CHECK(r.getX() == Catch::Approx(-9.6));
        CHECK(r.getY() == Catch::Approx(-29.4));
    }
    SECTION("Float scalar 0.5f") {
        Point r = p * 0.5f;
        CHECK(r.getX() == Catch::Approx(1.6).epsilon(EPS));
        CHECK(r.getY() == Catch::Approx(4.9).epsilon(EPS));
    }
    SECTION("Zero scalar gives origin") {
        Point r = p * 0;
        CHECK(r.getX() == Catch::Approx(0.0));
        CHECK(r.getY() == Catch::Approx(0.0));
    }
    SECTION("Scalar 1 leaves point unchanged") {
        Point r = p * 1;
        CHECK(r.getX() == Catch::Approx(p.getX()));
        CHECK(r.getY() == Catch::Approx(p.getY()));
    }
    SECTION("Original point is not modified") {
        (void)(p * 5);
        CHECK(p.getX() == Catch::Approx(3.2));
        CHECK(p.getY() == Catch::Approx(9.8));
    }
}

TEST_CASE("operator[] returns coordinate by axis character", "[index]") {
    Point p(3.2, 9.8);

    SECTION("'x' returns the x coordinate") {
        CHECK(p['x'] == Catch::Approx(3.2));
    }
    SECTION("'y' returns the y coordinate") {
        CHECK(p['y'] == Catch::Approx(9.8));
    }
    SECTION("'X' uppercase returns the x coordinate") {
        CHECK(p['X'] == Catch::Approx(3.2));
    }
    SECTION("'Y' uppercase returns the y coordinate") {
        CHECK(p['Y'] == Catch::Approx(9.8));
    }
    SECTION("Negative coordinates indexed correctly") {
        Point neg(-5.5, -2.2);
        CHECK(neg['x'] == Catch::Approx(-5.5));
        CHECK(neg['y'] == Catch::Approx(-2.2));
    }
    SECTION("Invalid axis 'z' throws std::invalid_argument") {
        CHECK_THROWS_AS(p['z'], std::invalid_argument);
    }
    SECTION("Invalid axis '0' throws std::invalid_argument") {
        CHECK_THROWS_AS(p[0], std::invalid_argument);
    }
    SECTION("Exception message mentions x or y") {

    }
}
