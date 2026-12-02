#pragma once

namespace team22::planting {
constexpr float minValue(float a, float b) { return a < b ? a : b; }
constexpr float maxValue(float a, float b) { return a > b ? a : b; }
struct Layout {
    bool alongZ;
    float length;
    float breadth;
    float spacing;
    float radius;
};
constexpr Layout makeLayout(float w, float d) {
    constexpr float rimClearance = .12f;
    const float length = maxValue(w, d) - 2 * rimClearance;
    const float breadth = minValue(w, d) - 2 * rimClearance;
    return {d > w, length, breadth, length * .291f,
            minValue(length * .165f, breadth * .43f)};
}
}
