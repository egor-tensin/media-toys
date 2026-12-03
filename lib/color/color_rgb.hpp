#pragma once

#include "color_hsv.hpp"

#include <cmath>
#include <cstdint>

struct RGB {
    float r = 0.;
    float g = 0.;
    float b = 0.;

    // clang-format off
    static constexpr RGB black() { return RGB{0., 0., 0.,}; }
    static constexpr RGB white() { return RGB{1., 1., 1.,}; }
    static constexpr RGB red()   { return RGB{1., 0., 0.,}; }
    static constexpr RGB green() { return RGB{0., 1., 0.,}; }
    static constexpr RGB blue()  { return RGB{0., 0., 1.,}; }
    // clang-format on

    static constexpr RGB from_hex(uint32_t hex_color) {
        return {
            .r = static_cast<float>((hex_color >> 16) & 0xFF) / 255.,
            .g = static_cast<float>((hex_color >> 8) & 0xFF) / 255.,
            .b = static_cast<float>(hex_color & 0xFF) / 255.,
        };
    }

    constexpr RGB lerp(const RGB& other, float t) const {
        // std::lerp on basic numbers is just a + t(b - a).
        // This is called linear interpolation, and I really do wish I was
        // smarter than I am.
        return {
            .r = std::lerp(r, other.r, t),
            .g = std::lerp(g, other.g, t),
            .b = std::lerp(b, other.b, t),
        };
    }
};
