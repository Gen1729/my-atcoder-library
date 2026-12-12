// C++17. Include this file to use the geometry2d library.
// Point and Line follow Sen_comp's articles [2, 3] referenced in geometry2d.md.
#ifndef MY_ATCODER_LIBRARY_GEOMETRY2D_CPP
#define MY_ATCODER_LIBRARY_GEOMETRY2D_CPP

#include <algorithm>
#include <cmath>
#include <istream>
#include <limits>
#include <numeric>
#include <optional>
#include <ostream>
#include <random>
#include <utility>
#include <vector>

namespace geometry2d {

inline constexpr double EPS = 1e-10;

inline int sgn(double a) {
    return (a > EPS) - (a < -EPS);
}

struct Point {
    double x = 0, y = 0;

    Point() = default;
    constexpr Point(double x, double y) : x(x), y(y) {}

    Point operator+() const { return *this; }
    Point operator-() const { return {-x, -y}; }
    Point operator+(const Point& b) const { return {x + b.x, y + b.y}; }
    Point operator-(const Point& b) const { return {x - b.x, y - b.y}; }
    Point operator*(double b) const { return {x * b, y * b}; }
    Point operator/(double b) const { return {x / b, y / b}; }

    Point operator+=(const Point& b) { return *this = *this + b; }
    Point operator-=(const Point& b) { return *this = *this - b; }
    Point operator*=(double b) { return *this = *this * b; }
    Point operator/=(double b) { return *this = *this / b; }

    double dot(const Point& b) const { return x * b.x + y * b.y; }
    double cross(const Point& b) const { return x * b.y - y * b.x; }
    double lengthSquare() const { return dot(*this); }
    double length() const { return std::hypot(x, y); }
    double distanceFrom(const Point& b) const { return (*this - b).length(); }
    Point normalized() const { return *this / length(); }
    bool isZero() const { return sgn(x) == 0 && sgn(y) == 0; }
    Point normalUnitVector() const { return Point(-y, x).normalized(); }
    Point rotation(double arg) const {
        double c = std::cos(arg), s = std::sin(arg);
        return {x * c - y * s, x * s + y * c};
    }
    double angle() const { return std::atan2(y, x); }

    // The original non-const member compares coordinates exactly.
    bool operator==(const Point& b) { return x == b.x && y == b.y; }
};

inline constexpr Point error_val{114514.0, -191981.0};

inline Point operator*(double a, const Point& b) { return b * a; }
inline bool operator==(const Point& a, const Point& b) { return (a - b).isZero(); }
inline bool operator!=(const Point& a, const Point& b) { return !operator==(a, b); }
inline bool operator<(const Point& a, const Point& b) {
    int dx = sgn(a.x - b.x);
    return dx == 0 ? sgn(a.y - b.y) < 0 : dx < 0;
}

template <class Char>
std::basic_ostream<Char>& operator<<(std::basic_ostream<Char>& out, const Point& p) {
    return out << out.widen('(') << p.x << out.widen(',') << p.y << out.widen(')');
}

template <class Char>
std::basic_istream<Char>& operator>>(std::basic_istream<Char>& in, Point& p) {
    return in >> p.x >> p.y;
}

inline int iSP(const Point& a, const Point& b, const Point& c) {
    Point u = b - a;
    int side = sgn(u.cross(c - a));
    if (side != 0) return side;
    if (sgn(u.dot(c - b)) > 0) return 2;
    if (sgn((-u).dot(c - a)) > 0) return -2;
    return 0;
}

inline int angletype(const Point& a, const Point& b, const Point& c) {
    return 1 - sgn((a - b).dot(c - b));
}

namespace line2d {

struct Line {
    Point begin, end;
    Line() = default;
    Line(const Point& begin, const Point& end) : begin(begin), end(end) {}
    Line(double a, double b, double c) {
        if (sgn(b) == 0) {
            begin = {-c / a, 0};
            end = {-c / a, 1};
        } else {
            begin = {0, -c / b};
            end = {1, -(a + c) / b};
        }
    }
    Point vec() const { return end - begin; }
    Point countervec() const { return begin - end; }
};

using Ray = Line;
using Segment = Line;

inline Point lineIntersection(const Line& a, const Line& b) {
    Point u = a.vec(), v = b.vec();
    double det = u.cross(v);
    if (sgn(det) == 0) return error_val;
    // Historical API: even intersections behind a.begin use a positive offset.
    return a.begin + u * std::abs((b.end - a.begin).cross(v) / det);
}

inline std::pair<bool, Point> segmentIntersection(const Segment& a, const Segment& b) {
    if (iSP(a.begin, a.end, b.begin) * iSP(a.begin, a.end, b.end) > 0 ||
        iSP(b.begin, b.end, a.begin) * iSP(b.begin, b.end, a.end) > 0)
        return {false, error_val};
    if (a.vec().cross(b.vec()) == 0) return {true, error_val};
    return {true, lineIntersection(a, b)};
}

inline double distanceBetweenPointAndLine(const Point& p, const Line& l) {
    return std::abs(l.vec().cross(p - l.begin)) / l.vec().length();
}

inline double distanceBetweenPointAndRay(const Point& p, const Ray& r) {
    if (sgn((p - r.begin).dot(r.vec())) < 0) return p.distanceFrom(r.begin);
    return distanceBetweenPointAndLine(p, r);
}

inline double distanceBetweenPointAndSegment(const Point& p, const Segment& s) {
    if (sgn(s.vec().dot(p - s.begin)) < 0 || sgn(s.countervec().dot(p - s.end)) < 0)
        return std::min(p.distanceFrom(s.begin), p.distanceFrom(s.end));
    return distanceBetweenPointAndLine(p, s);
}

inline double distanceBetweenSegmentAndSegment(const Segment& a, const Segment& b) {
    if (segmentIntersection(a, b).first) return 0;
    return std::min({distanceBetweenPointAndSegment(a.begin, b),
                     distanceBetweenPointAndSegment(a.end, b),
                     distanceBetweenPointAndSegment(b.begin, a),
                     distanceBetweenPointAndSegment(b.end, a)});
}

inline Point projection(const Point& p, const Line& l) {
    Point u = l.vec();
    return l.begin + u * ((p - l.begin).dot(u) / u.lengthSquare());
}

inline Point reflection(const Point& p, const Line& l) {
    return p + 2 * (projection(p, l) - p);
}

} // namespace line2d

namespace detail {

inline bool lexLess(const Point& a, const Point& b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}

inline bool sameCoordinates(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

inline int turn(const Point& a, const Point& b, const Point& c) {
    return sgn((b - a).cross(c - a));
}

inline double pointSegmentDistance(const Point& p, const line2d::Segment& s) {
    if (sameCoordinates(s.begin, s.end)) return p.distanceFrom(s.begin);
    Point u = s.vec().normalized();
    if ((p - s.begin).dot(u) <= 0) return p.distanceFrom(s.begin);
    if ((p - s.end).dot(u) >= 0) return p.distanceFrom(s.end);
    return std::abs(u.cross(p - s.begin));
}

inline double pointRayDistance(const Point& p, const line2d::Ray& r) {
    Point u = r.vec().normalized();
    if ((p - r.begin).dot(u) <= 0) return p.distanceFrom(r.begin);
    return std::abs(u.cross(p - r.begin));
}

inline double halfChord(double radius, double offset) {
    return std::sqrt(std::max(0.0, (radius - offset) * (radius + offset)));
}

} // namespace detail

namespace circle2d {

struct Circle {
    Point center;
    double radius = 0;
    Circle() = default;
    Circle(const Point& center, double radius) : center(center), radius(radius) {}
};

inline Circle diameterCircle(const Point& a, const Point& b) {
    return {a + (b - a) / 2, a.distanceFrom(b) / 2};
}

inline Point pointOnCircle(const Circle& c, double theta) {
    return c.center + c.radius * Point(std::cos(theta), std::sin(theta));
}

inline double area(const Circle& c) { return std::acos(-1.0) * c.radius * c.radius; }
inline double circumference(const Circle& c) { return 2 * std::acos(-1.0) * c.radius; }
inline double arcLength(const Circle& c, double theta) { return c.radius * theta; }
inline double sectorArea(const Circle& c, double theta) { return c.radius * c.radius * theta / 2; }
inline double segmentArea(const Circle& c, double theta) {
    return sectorArea(c, theta - std::sin(theta));
}

inline int contains(const Circle& c, const Point& p) {
    return 1 - sgn(p.distanceFrom(c.center) - c.radius);
}

inline int circleRelation(const Circle& a, const Circle& b) {
    double d = a.center.distanceFrom(b.center), diff = std::abs(a.radius - b.radius);
    if (sgn(d) == 0 && sgn(diff) == 0) return -1;
    int inner = sgn(d - diff);
    if (inner <= 0) return 1 + inner;
    return 3 + sgn(d - (a.radius + b.radius));
}

inline std::vector<Point> circleLineIntersection(const Circle& c, const line2d::Line& l) {
    Point u = l.vec().normalized();
    double offset = u.cross(c.center - l.begin);
    int side = sgn(std::abs(offset) - c.radius);
    if (side > 0) return {};
    if (c.radius == 0) return {c.center};
    Point foot = c.center - Point(-u.y, u.x) * offset;
    if (side == 0) return {foot};
    Point delta = u * detail::halfChord(c.radius, offset);
    return {foot - delta, foot + delta};
}

inline std::vector<Point> circleRayIntersection(const Circle& c, const line2d::Ray& r) {
    auto hits = circleLineIntersection(c, r);
    Point u = r.vec().normalized();
    hits.erase(std::remove_if(hits.begin(), hits.end(), [&](const Point& p) {
        return sgn((p - r.begin).dot(u)) < 0;
    }), hits.end());
    return hits;
}

inline std::vector<Point> circleSegmentIntersection(const Circle& c, const line2d::Segment& s) {
    if (detail::sameCoordinates(s.begin, s.end)) {
        if (contains(c, s.begin) == 1) return {s.begin};
        return {};
    }
    auto hits = circleRayIntersection(c, s);
    Point u = s.vec().normalized();
    hits.erase(std::remove_if(hits.begin(), hits.end(), [&](const Point& p) {
        return sgn((p - s.end).dot(u)) > 0;
    }), hits.end());
    return hits;
}

inline std::pair<int, std::vector<Point>> circleCircleIntersection(const Circle& a, const Circle& b) {
    if (a.radius == 0 || b.radius == 0) {
        const Circle& other = a.radius == 0 ? b : a;
        Point p = a.radius == 0 ? a.center : b.center;
        if (contains(other, p) == 1) return {1, {p}};
        return {0, {}};
    }
    int relation = circleRelation(a, b);
    if (relation == -1) return {-1, {}};
    if (relation == 0 || relation == 4) return {0, {}};
    Point direction = b.center - a.center;
    double d = direction.length();
    Point u = direction / d;
    double x = (d + (a.radius - b.radius) * (a.radius + b.radius) / d) / 2;
    Point foot = a.center + u * x;
    if (relation != 2) return {1, {foot}};
    Point offset = Point(-u.y, u.x) * detail::halfChord(a.radius, x);
    return {2, {foot + offset, foot - offset}};
}

inline bool intersectsCircleLine(const Circle& c, const line2d::Line& l) {
    return !circleLineIntersection(c, l).empty();
}
inline bool intersectsCircleRay(const Circle& c, const line2d::Ray& r) {
    return !circleRayIntersection(c, r).empty();
}
inline bool intersectsCircleSegment(const Circle& c, const line2d::Segment& s) {
    return !circleSegmentIntersection(c, s).empty();
}
inline bool intersectsCircleCircle(const Circle& a, const Circle& b) {
    return circleCircleIntersection(a, b).first != 0;
}

inline bool overlapsDiskLine(const Circle& c, const line2d::Line& l) {
    return sgn(line2d::distanceBetweenPointAndLine(c.center, l) - c.radius) <= 0;
}
inline bool overlapsDiskRay(const Circle& c, const line2d::Ray& r) {
    return sgn(detail::pointRayDistance(c.center, r) - c.radius) <= 0;
}
inline bool overlapsDiskSegment(const Circle& c, const line2d::Segment& s) {
    return sgn(detail::pointSegmentDistance(c.center, s) - c.radius) <= 0;
}
inline bool overlapsDiskDisk(const Circle& a, const Circle& b) {
    return sgn(a.center.distanceFrom(b.center) - (a.radius + b.radius)) <= 0;
}

inline double distanceBetweenPointAndCircle(const Point& p, const Circle& c) {
    return std::abs(p.distanceFrom(c.center) - c.radius);
}
inline double distanceBetweenPointAndDisk(const Point& p, const Circle& c) {
    return std::max(0.0, p.distanceFrom(c.center) - c.radius);
}
inline double distanceBetweenDiskAndLine(const Circle& c, const line2d::Line& l) {
    return std::max(0.0, line2d::distanceBetweenPointAndLine(c.center, l) - c.radius);
}
inline double distanceBetweenDiskAndRay(const Circle& c, const line2d::Ray& r) {
    return std::max(0.0, detail::pointRayDistance(c.center, r) - c.radius);
}
inline double distanceBetweenDiskAndSegment(const Circle& c, const line2d::Segment& s) {
    return std::max(0.0, detail::pointSegmentDistance(c.center, s) - c.radius);
}
inline double distanceBetweenCircleAndLine(const Circle& c, const line2d::Line& l) {
    return distanceBetweenDiskAndLine(c, l);
}
inline double distanceBetweenCircleAndRay(const Circle& c, const line2d::Ray& r) {
    return distanceBetweenDiskAndRay(c, r);
}
inline double distanceBetweenCircleAndSegment(const Circle& c, const line2d::Segment& s) {
    double farthest = std::max(c.center.distanceFrom(s.begin), c.center.distanceFrom(s.end));
    return std::max(distanceBetweenDiskAndSegment(c, s), c.radius - farthest);
}
inline double distanceBetweenDiskAndDisk(const Circle& a, const Circle& b) {
    return std::max(0.0, a.center.distanceFrom(b.center) - (a.radius + b.radius));
}
inline double distanceBetweenCircleAndCircle(const Circle& a, const Circle& b) {
    double d = a.center.distanceFrom(b.center);
    return std::max({0.0, d - (a.radius + b.radius), std::abs(a.radius - b.radius) - d});
}

inline std::vector<Point> tangentPoints(const Circle& c, const Point& p) {
    int position = contains(c, p);
    if (position == 2) return {};
    if (position == 1) return {p};
    Point direction = p - c.center;
    double d = direction.length(), ratio = c.radius / d;
    Point u = direction / d;
    Point foot = c.center + (c.radius * ratio) * u;
    Point delta = (c.radius * detail::halfChord(1, ratio)) * Point(-u.y, u.x);
    return {foot + delta, foot - delta};
}

inline std::vector<line2d::Line> tangentLines(const Circle& c, const Point& p) {
    std::vector<line2d::Line> lines;
    for (const Point& t : tangentPoints(c, p))
        lines.emplace_back(t, t + (t - c.center).normalUnitVector());
    return lines;
}

inline std::pair<int, std::vector<line2d::Line>> commonTangents(const Circle& a, const Circle& b) {
    int count = circleRelation(a, b);
    if (count <= 0) return {count, {}};
    Point direction = b.center - a.center;
    double d = direction.length();
    Point u = direction / d, perp(-u.y, u.x);
    std::vector<line2d::Line> lines;
    // The signed radius selects contacts on the same or opposite sides of a tangent.
    for (double signedRadius : {b.radius, -b.radius}) {
        double diff = a.radius - signedRadius;
        int side = sgn(d - std::abs(diff));
        if (side < 0) continue;
        double cosine = std::clamp(diff / d, -1.0, 1.0);
        double sine = side == 0 ? 0 : detail::halfChord(1, cosine);
        for (int sign : {1, -1}) {
            Point normal = side == 0 ? (diff < 0 ? -u : u) : cosine * u + (sign * sine) * perp;
            Point t = a.center + a.radius * normal;
            lines.emplace_back(t, t + Point(-normal.y, normal.x));
            if (side == 0) break;
        }
    }
    return {count, lines};
}

inline double intersectionArea(const Circle& a, const Circle& b) {
    if (a.radius == 0 || b.radius == 0) return 0;
    int relation = circleRelation(a, b);
    if (relation >= 3) return 0;
    if (relation <= 1) return std::min(area(a), area(b));
    double d = a.center.distanceFrom(b.center);
    double delta = (a.radius - b.radius) * (a.radius + b.radius) / d;
    auto angle = [](double chordOffset, double radius) {
        return 2 * std::acos(std::clamp(chordOffset / radius, -1.0, 1.0));
    };
    return segmentArea(a, angle((d + delta) / 2, a.radius)) +
           segmentArea(b, angle((d - delta) / 2, b.radius));
}

inline double unionArea(const Circle& a, const Circle& b) {
    return area(a) + area(b) - intersectionArea(a, b);
}

namespace internal {

// Given two nonparallel displacements from a, solve for the circumcenter.
inline Circle throughThree(const Point& a, const Point& u, const Point& v, double det) {
    Point w = u.lengthSquare() * v - v.lengthSquare() * u;
    Point offset = Point(w.y, -w.x) / (2 * det);
    return {a + offset, offset.length()};
}

} // namespace internal

inline std::optional<Circle> circumcircle(const Point& a, const Point& b, const Point& c) {
    Point u = b - a, v = c - a;
    double det = u.cross(v);
    if (sgn(det) == 0) return std::nullopt;
    return internal::throughThree(a, u, v, det);
}

inline std::optional<Circle> incircle(const Point& a, const Point& b, const Point& c) {
    Point u = b - a, v = c - a;
    double twiceArea = std::abs(u.cross(v));
    if (sgn(twiceArea) == 0) return std::nullopt;
    double ab = u.length(), ca = v.length(), perimeter = ab + ca + b.distanceFrom(c);
    return Circle(a + (ca * u + ab * v) / perimeter, twiceArea / perimeter);
}

inline std::optional<Circle> minimumEnclosingCircle(const std::vector<Point>& points) {
    if (points.empty()) return std::nullopt;
    auto order = points;
    std::mt19937 rng(std::random_device{}());
    std::shuffle(order.begin(), order.end(), rng);
    Circle disk(order.front(), 0);
    // Bound roundoff relative to this disk so distinct points in a tiny input
    // still force the radius to grow, including when the current radius is zero.
    auto covered = [&](const Point& p) {
        double tolerance = std::min(EPS, 8 * std::numeric_limits<double>::epsilon() * disk.radius);
        return disk.center.distanceFrom(p) <= disk.radius + tolerance;
    };
    for (std::size_t i = 1; i < order.size(); ++i) {
        if (covered(order[i])) continue;
        disk = Circle(order[i], 0);
        for (std::size_t j = 0; j < i; ++j) {
            if (covered(order[j])) continue;
            disk = diameterCircle(order[i], order[j]);
            for (std::size_t k = 0; k < j; ++k) {
                if (covered(order[k])) continue;
                // i and j stay on the boundary while reinserting the earlier points.
                Point u = order[j] - order[i], v = order[k] - order[i];
                double det = u.cross(v);
                if (det != 0) {
                    disk = internal::throughThree(order[i], u, v, det);
                } else {
                    Circle ik = diameterCircle(order[i], order[k]);
                    Circle jk = diameterCircle(order[j], order[k]);
                    disk = ik.radius > jk.radius ? ik : jk;
                }
            }
        }
    }
    return disk;
}

} // namespace circle2d

namespace polygon2d {

using Polygon = std::vector<Point>;

inline std::vector<line2d::Segment> edges(const Polygon& p) {
    std::vector<line2d::Segment> result;
    if (p.size() < 2) return result;
    for (std::size_t i = 1; i < p.size(); ++i)
        result.emplace_back(p[i - 1], p[i]);
    if (p.size() > 2) result.emplace_back(p.back(), p.front());
    return result;
}

inline double signedArea(const Polygon& p) {
    // Translate to the first vertex to avoid cancellation far from the origin.
    double twiceArea = 0;
    for (std::size_t i = 2; i < p.size(); ++i)
        twiceArea += (p[i - 1] - p[0]).cross(p[i] - p[0]);
    return twiceArea / 2;
}

inline double area(const Polygon& p) { return std::abs(signedArea(p)); }

inline double perimeter(const Polygon& p) {
    double sum = 0;
    for (std::size_t i = 0; i < p.size(); ++i)
        sum += p[i].distanceFrom(p[(i + 1) % p.size()]);
    return sum;
}

inline int orientation(const Polygon& p) { return sgn(signedArea(p)); }

inline Point centroid(const Polygon& p) {
    Point moment;
    double twiceArea = 0;
    for (std::size_t i = 2; i < p.size(); ++i) {
        Point u = p[i - 1] - p[0], v = p[i] - p[0];
        double weight = u.cross(v);
        moment += (u + v) * weight;
        twiceArea += weight;
    }
    return p[0] + moment / (3 * twiceArea);
}

inline bool isSimple(const Polygon& p) {
    int n = static_cast<int>(p.size());
    if (n < 3 || orientation(p) == 0) return false;
    auto sides = edges(p);
    for (int i = 0; i < n; ++i) {
        if (detail::sameCoordinates(sides[i].begin, sides[i].end)) return false;
        // Adjacent collinear edges may continue forward, but may not backtrack.
        Point u = sides[i].vec(), v = sides[(i + 1) % n].vec();
        if (sgn(u.cross(v)) == 0 && sgn(u.dot(v)) < 0) return false;
        for (int j = i + 2; j < n; ++j) {
            if (i == 0 && j == n - 1) continue;
            if (line2d::segmentIntersection(sides[i], sides[j]).first) return false;
        }
    }
    return true;
}

inline bool isConvex(const Polygon& p, bool strict = false) {
    int direction = orientation(p);
    if (direction == 0) return false;
    for (std::size_t i = 0; i < p.size(); ++i) {
        int side = detail::turn(p[i], p[(i + 1) % p.size()], p[(i + 2) % p.size()]);
        if (side * direction < 0 || (strict && side == 0)) return false;
    }
    return true;
}

inline Polygon convexHull(const std::vector<Point>& points, bool includeCollinear = false) {
    Polygon sorted = points;
    std::sort(sorted.begin(), sorted.end(), detail::lexLess);
    sorted.erase(std::unique(sorted.begin(), sorted.end(), detail::sameCoordinates), sorted.end());
    if (sorted.size() <= 2) return sorted;
    if (std::all_of(sorted.begin(), sorted.end(), [&](const Point& p) {
        return detail::turn(sorted.front(), sorted.back(), p) == 0;
    })) {
        if (includeCollinear) return sorted;
        return {sorted.front(), sorted.back()};
    }
    auto chain = [&](auto first, auto last) {
        Polygon half;
        for (; first != last; ++first) {
            while (half.size() >= 2) {
                int side = detail::turn(half[half.size() - 2], half.back(), *first);
                if (side > 0 || (side == 0 && includeCollinear)) break;
                half.pop_back();
            }
            half.push_back(*first);
        }
        half.pop_back(); // The other chain starts at this endpoint.
        return half;
    };
    Polygon lower = chain(sorted.begin(), sorted.end());
    Polygon upper = chain(sorted.rbegin(), sorted.rend());
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

inline int contains(const Polygon& p, const Point& q) {
    if (p.empty()) return 0;
    if (p.size() == 1) return sgn(q.distanceFrom(p[0])) == 0;
    if (p.size() == 2) return iSP(p[0], p[1], q) == 0;
    bool inside = false;
    for (std::size_t i = 0; i < p.size(); ++i) {
        const Point& a = p[i];
        const Point& b = p[(i + 1) % p.size()];
        int side = iSP(a, b, q);
        if (side == 0) return 1;
        if ((a.y <= q.y && q.y < b.y && side == 1) ||
            (b.y <= q.y && q.y < a.y && side == -1)) inside = !inside;
    }
    return inside ? 2 : 0;
}

namespace internal {

// Inside the angular wedge at p[0], find the two rays bracketing direction.
inline int fanSector(const Polygon& p, const Point& direction) {
    int lo = 1, hi = static_cast<int>(p.size()) - 1;
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (sgn((p[mid] - p[0]).cross(direction)) >= 0) lo = mid;
        else hi = mid;
    }
    return lo;
}

} // namespace internal

inline int containsConvex(const Polygon& p, const Point& q) {
    if (p.size() <= 2) return contains(p, q);
    int first = detail::turn(p[0], p[1], q), last = detail::turn(p[0], p.back(), q);
    if (first < 0 || last > 0) return 0;
    if (first == 0) return iSP(p[0], p[1], q) == 0;
    if (last == 0) return iSP(p[0], p.back(), q) == 0;
    int i = internal::fanSector(p, q - p[0]);
    return 1 + detail::turn(p[i], p[i + 1], q);
}

inline Polygon convexCut(const Polygon& p, const line2d::Line& l) {
    Polygon clipped;
    for (std::size_t i = 0; i < p.size(); ++i) {
        const Point& a = p[i];
        const Point& b = p[(i + 1) % p.size()];
        double from = l.vec().cross(a - l.begin), to = l.vec().cross(b - l.begin);
        if (sgn(from) >= 0) clipped.push_back(a);
        // Traverse a two-vertex segment only once when generating a crossing.
        if ((p.size() > 2 || i == 0) && sgn(from) * sgn(to) < 0)
            clipped.push_back(a + (b - a) * (from / (from - to)));
    }
    if (clipped.empty()) return {};
    clipped.erase(std::unique(clipped.begin(), clipped.end(), detail::sameCoordinates), clipped.end());
    if (clipped.size() > 1 && detail::sameCoordinates(clipped.front(), clipped.back()))
        clipped.pop_back();

    Polygon corners;
    for (std::size_t i = 0; i < clipped.size(); ++i) {
        const Point& prev = clipped[i == 0 ? clipped.size() - 1 : i - 1];
        const Point& next = clipped[(i + 1) % clipped.size()];
        if (detail::turn(prev, clipped[i], next) != 0) corners.push_back(clipped[i]);
    }
    if (corners.size() < 3) {
        auto ends = std::minmax_element(clipped.begin(), clipped.end(), detail::lexLess);
        if (detail::sameCoordinates(*ends.first, *ends.second)) return {*ends.first};
        return {*ends.first, *ends.second};
    }
    std::rotate(corners.begin(), std::min_element(corners.begin(), corners.end(), detail::lexLess),
                corners.end());
    return corners;
}

inline Polygon convexIntersection(const Polygon& p, const Polygon& q) {
    Polygon result = p;
    for (std::size_t i = 0; i < q.size() && !result.empty(); ++i)
        result = convexCut(result, {q[i], q[(i + 1) % q.size()]});
    return result;
}

inline double convexIntersectionArea(const Polygon& p, const Polygon& q) {
    return area(convexIntersection(p, q));
}
inline double convexUnionArea(const Polygon& p, const Polygon& q) {
    return area(p) + area(q) - convexIntersectionArea(p, q);
}

inline std::pair<int, int> convexDiameterPair(const Polygon& p) {
    int n = static_cast<int>(p.size());
    if (n <= 2) return {0, n - 1};
    std::pair<int, int> best{0, 1};
    double bestSquared = (p[1] - p[0]).lengthSquare();
    auto consider = [&](int i, int j) {
        double squared = (p[i] - p[j]).lengthSquare();
        if (squared > bestSquared) {
            bestSquared = squared;
            best = {i, j};
        }
    };
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int next = (i + 1) % n;
        Point edge = p[next] - p[i];
        while (edge.cross(p[(j + 1) % n] - p[j]) > 0) j = (j + 1) % n;
        consider(i, j);
        consider(next, j);
        // Parallel opposite edges have two vertices on the same supporting line.
        if (edge.cross(p[(j + 1) % n] - p[j]) == 0) {
            consider(i, (j + 1) % n);
            consider(next, (j + 1) % n);
        }
    }
    return best;
}

inline double convexDiameter(const Polygon& p) {
    auto [i, j] = convexDiameterPair(p);
    return p[i].distanceFrom(p[j]);
}

inline std::pair<int, int> farthestPair(const std::vector<Point>& points) {
    Polygon hull = convexHull(points);
    if (hull.size() == 1) return {0, 1};
    auto [a, b] = convexDiameterPair(hull);
    auto indexOf = [&](const Point& p) {
        return static_cast<int>(std::find_if(points.begin(), points.end(), [&](const Point& q) {
            return detail::sameCoordinates(p, q);
        }) - points.begin());
    };
    return {indexOf(hull[a]), indexOf(hull[b])};
}

inline std::pair<int, int> closestPair(const std::vector<Point>& points) {
    int n = static_cast<int>(points.size());
    std::vector<int> order(n), buffer(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        return detail::lexLess(points[a], points[b]);
    });
    for (int i = 1; i < n; ++i)
        if (detail::sameCoordinates(points[order[i - 1]], points[order[i]]))
            return {order[i - 1], order[i]};

    std::pair<int, int> best{order[0], order[1]};
    double distance = points[best.first].distanceFrom(points[best.second]);
    auto byY = [&](int a, int b) { return points[a].y < points[b].y; };
    // Enter sorted by x, return sorted by y. Reuse the merge buffer for the strip.
    auto solve = [&](auto& self, int lo, int hi) -> void {
        if (hi - lo <= 1) return;
        int mid = lo + (hi - lo) / 2;
        double split = points[order[mid]].x;
        self(self, lo, mid);
        self(self, mid, hi);
        std::merge(order.begin() + lo, order.begin() + mid, order.begin() + mid, order.begin() + hi,
                   buffer.begin() + lo, byY);
        std::copy(buffer.begin() + lo, buffer.begin() + hi, order.begin() + lo);
        int end = lo;
        for (int pos = lo; pos < hi; ++pos) {
            int a = order[pos];
            if (std::abs(points[a].x - split) >= distance) continue;
            for (int j = end - 1; j >= lo; --j) {
                int b = buffer[j];
                if (points[a].y - points[b].y >= distance) break;
                double candidate = points[a].distanceFrom(points[b]);
                if (candidate < distance) {
                    distance = candidate;
                    best = {a, b};
                }
            }
            buffer[end++] = a;
        }
    };
    solve(solve, 0, n);
    return best;
}

inline std::pair<int, int> convexTangentIndices(const Polygon& p, const Point& q) {
    int n = static_cast<int>(p.size());
    auto visible = [&](int i) { return detail::turn(p[i], p[(i + 1) % n], q) < 0; };
    // Visible edges form one circular interval. If both edges at vertex 0
    // agree, a ray through its fan finds an edge of the opposite kind.
    int front = 0, back = n - 1;
    if (visible(0) && visible(n - 1)) back = internal::fanSector(p, p[0] - q);
    else if (!visible(0) && !visible(n - 1)) front = internal::fanSector(p, q - p[0]);
    else if (!visible(0)) std::swap(front, back);

    auto transition = [&](int lo, int hi, bool initial) {
        if (hi < lo) hi += n;
        while (hi - lo > 1) {
            int mid = lo + (hi - lo) / 2;
            if (visible(mid % n) == initial) lo = mid;
            else hi = mid;
        }
        return hi % n;
    };
    return {transition(front, back, true), transition(back, front, false)};
}

inline bool intersectsPolygonSegment(const Polygon& p, const line2d::Segment& s) {
    if (detail::sameCoordinates(s.begin, s.end)) return contains(p, s.begin) == 1;
    for (const auto& side : edges(p))
        if (line2d::segmentIntersection(side, s).first) return true;
    return false;
}

inline bool overlapsPolygonSegment(const Polygon& p, const line2d::Segment& s) {
    return contains(p, s.begin) != 0 || contains(p, s.end) != 0 || intersectsPolygonSegment(p, s);
}

inline bool intersectsPolygonPolygon(const Polygon& p, const Polygon& q) {
    auto sides = edges(q);
    for (const auto& a : edges(p))
        for (const auto& b : sides)
            if (line2d::segmentIntersection(a, b).first) return true;
    return false;
}

inline bool overlapsPolygonPolygon(const Polygon& p, const Polygon& q) {
    return intersectsPolygonPolygon(p, q) || contains(p, q.front()) || contains(q, p.front());
}

inline double distanceBetweenPointAndPolygonBoundary(const Point& q, const Polygon& p) {
    double result = std::numeric_limits<double>::infinity();
    for (const auto& side : edges(p))
        result = std::min(result, detail::pointSegmentDistance(q, side));
    return result;
}

inline double distanceBetweenPointAndPolygon(const Point& q, const Polygon& p) {
    return contains(p, q) ? 0 : distanceBetweenPointAndPolygonBoundary(q, p);
}

inline double distanceBetweenPolygonBoundaries(const Polygon& p, const Polygon& q) {
    double result = std::numeric_limits<double>::infinity();
    auto sides = edges(q);
    for (const auto& a : edges(p)) {
        for (const auto& b : sides) {
            result = std::min(result, line2d::distanceBetweenSegmentAndSegment(a, b));
            if (result == 0) return 0;
        }
    }
    return result;
}

inline double distanceBetweenPolygonAndPolygon(const Polygon& p, const Polygon& q) {
    if (contains(p, q.front()) || contains(q, p.front())) return 0;
    return distanceBetweenPolygonBoundaries(p, q);
}

inline double polygonCircleIntersectionArea(const Polygon& p, const circle2d::Circle& c) {
    if (c.radius == 0) return 0;
    circle2d::Circle disk({}, c.radius);
    double twiceArea = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        Point a = p[i] - c.center, b = p[(i + 1) % p.size()] - c.center;
        Point prev = a;
        auto addPiece = [&](const Point& next) {
            double cross = prev.cross(next);
            if (circle2d::contains(disk, (prev + next) / 2))
                twiceArea += cross;
            else
                twiceArea += c.radius * c.radius * std::atan2(cross, prev.dot(next));
            prev = next;
        };
        for (const Point& hit : circle2d::circleSegmentIntersection(disk, {a, b}))
            if ((hit - a).dot(b - a) > 0 && (hit - b).dot(b - a) < 0) addPiece(hit);
        addPiece(b);
    }
    return std::abs(twiceArea) / 2;
}

inline double polygonCircleUnionArea(const Polygon& p, const circle2d::Circle& c) {
    return area(p) + circle2d::area(c) - polygonCircleIntersectionArea(p, c);
}

inline double triangleArea(const Point& a, const Point& b, const Point& c) {
    return std::abs((b - a).cross(c - a)) / 2;
}

inline Point triangleCentroid(const Point& a, const Point& b, const Point& c) {
    return a + ((b - a) + (c - a)) / 3;
}

inline std::optional<Point> triangleIncenter(const Point& a, const Point& b, const Point& c) {
    auto circle = circle2d::incircle(a, b, c);
    if (!circle) return std::nullopt;
    return circle->center;
}

inline std::optional<Point> triangleCircumcenter(const Point& a, const Point& b, const Point& c) {
    auto circle = circle2d::circumcircle(a, b, c);
    if (!circle) return std::nullopt;
    return circle->center;
}

inline std::optional<Point> triangleOrthocenter(const Point& a, const Point& b, const Point& c) {
    auto o = triangleCircumcenter(a, b, c);
    if (!o) return std::nullopt;
    return a + (b - *o) + (c - *o);
}

} // namespace polygon2d
} // namespace geometry2d

#endif // MY_ATCODER_LIBRARY_GEOMETRY2D_CPP
