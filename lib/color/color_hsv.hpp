#pragma once

#include "color_rgb.hpp"

struct HSV {
    float h = 0.; // [0, 360]
    float s = 0.; // [0, 1]
    float v = 0.; // [0, 1]

    constexpr RGB to_rgb() const {
        const auto c = v * s;
        const auto x = c * (1 - std::abs(std::fmod(h / 60, 2.) - 1));
        const auto m = v - c;

        RGB result{};

        // The HSV color wheel is divided into 6 sectors:
        // < 60 - red to yellow,
        // < 120 - yellow to green,
        // < 180 - green to cyan,
        // < 240 - cyan to blue,
        // < 300 - blue to magenta
        // < 360 - magenta back to red again.
        if (h < 60.)
            result = {c, x, 0.};
        else if (h < 120.)
            result = {x, c, 0.};
        else if (h < 180.)
            result = {0., c, x};
        else if (h < 240.)
            result = {0., x, c};
        else if (h < 300.)
            result = {x, 0., c};
        else
            result = {c, 0., x};

        return {result.r + m, result.g + m, result.b + m};
    }
};
