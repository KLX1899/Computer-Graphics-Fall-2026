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
    const float length = maxValue(w, d) - .24f;
    const float breadth = minValue(w, d) - .24f;
    return {d > w, length, breadth, length * .291f,
            minValue(length * .165f, breadth * .43f)};
}
}
