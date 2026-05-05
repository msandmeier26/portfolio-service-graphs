// node_data.hpp
// defines possible NodeData for the graph library
#pragma once
#include <ostream>
#include <cmath>
#include <variant>
#include <vector>
#include <utility>   // for std::pair

struct Coordinates {
    double x;
    double y;
};

// << Overload for Coordinates
inline std::ostream& operator<<(std::ostream& os, const Coordinates& c) {
    return os << "(" << c.x << ", " << c.y << ")";
}

// << Overload for std::monostate
inline std::ostream& operator<<(std::ostream& os, std::monostate) {
    return os << "(no data)";
}

inline bool operator==(const Coordinates& a, const Coordinates& b) {
    return a.x == b.x && a.y == b.y;
}

inline bool operator!=(const Coordinates& a, const Coordinates& b) {
    return !(a == b);
}

inline Coordinates operator+(const Coordinates& a, const Coordinates& b) {
    return {a.x + b.x, a.y + b.y};
}

inline Coordinates operator-(const Coordinates& a, const Coordinates& b) {
    return {a.x - b.x, a.y - b.y};
}

inline double distance(const Coordinates& a, const Coordinates& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

// === Print overloads for standard library types ===
// Order matters: define pair before vector, since vector<pair<...>> uses pair's 

// << Overload for std::pair
template <typename A, typename B>
std::ostream& operator<<(std::ostream& os, const std::pair<A, B>& p) {
    return os << "(" << p.first << " -> " << p.second << ")";
}

// Add new container overloads above this line if they should be usable from vector

// << Overload for std::vector
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    os << "[";
    bool first = true;
    for (const auto& element : v) {
        if (!first) os << ", ";
        os << element;
        first = false;
    }
    os << "]";
    return os;
}

// Add new container overloads here if they don't need to be nested inside vector