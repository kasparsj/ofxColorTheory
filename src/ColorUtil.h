#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORUTIL_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORUTIL_H_

#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>
#ifdef OF_VERSION
#include <glm/vec3.hpp>
#endif

namespace ofxColorTheory {

inline constexpr std::size_t kRybWheelSize = 25;

// Supported interpolation color spaces.
enum class ColorSpace : int {
    Rgb = 0,
    Hsb = 1,
    Lch = 2,
};

// Backward compatible aliases.
[[deprecated("Use ColorSpace::Rgb")]] inline constexpr int COLORSPACE_RGB = static_cast<int>(ColorSpace::Rgb);
[[deprecated("Use ColorSpace::Hsb")]] inline constexpr int COLORSPACE_HSB = static_cast<int>(ColorSpace::Hsb);
[[deprecated("Use ColorSpace::Lch")]] inline constexpr int COLORSPACE_LCH = static_cast<int>(ColorSpace::Lch);

inline constexpr ColorSpace colorSpaceFromInt(int value) noexcept {
    switch (value) {
        case 0:
            return ColorSpace::Rgb;
        case 1:
            return ColorSpace::Hsb;
        case 2:
        default:
            return ColorSpace::Lch;
    }
}

inline constexpr int colorSpaceToInt(ColorSpace colorSpace) noexcept {
    return static_cast<int>(colorSpace);
}

struct Vector3f {
    float x;
    float y;
    float z;

    constexpr Vector3f() : x(0.0f), y(0.0f), z(0.0f) {}
    constexpr Vector3f(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

#ifdef OF_VERSION
    Vector3f(const glm::vec3& v) : x(v.x), y(v.y), z(v.z) {}

    operator glm::vec3() const {
        return glm::vec3(x, y, z);
    }
#endif
};

inline float clamp(float value, float minValue, float maxValue) {
    return std::max(minValue, std::min(maxValue, value));
}

inline void xyzToRgb(const Vector3f& xyz, float& r, float& g, float& b) {
    const float x = clamp(xyz.x, 0.0f, 95.047f) / 100.0f;
    const float y = xyz.y / 100.0f;
    const float z = xyz.z / 100.0f;

    r = x * 3.2406f + y * -1.5372f + z * -0.4986f;
    g = x * -0.9689f + y * 1.8758f + z * 0.0415f;
    b = x * 0.0557f + y * -0.2040f + z * 1.0570f;

    if (r > 0.0031308f) {
        r = 1.055f * std::pow(r, 1.0f / 2.4f) - 0.055f;
    } else {
        r = 12.92f * r;
    }

    if (g > 0.0031308f) {
        g = 1.055f * std::pow(g, 1.0f / 2.4f) - 0.055f;
    } else {
        g = 12.92f * g;
    }

    if (b > 0.0031308f) {
        b = 1.055f * std::pow(b, 1.0f / 2.4f) - 0.055f;
    } else {
        b = 12.92f * b;
    }

    r = clamp(r, 0.0f, 1.0f);
    g = clamp(g, 0.0f, 1.0f);
    b = clamp(b, 0.0f, 1.0f);
}

class ColorUtil {
public:
    template<typename T>
    static float channelLimit() {
        return static_cast<float>(T::limit());
    }

    template<typename T>
    static float clampChannel(float value) {
        return clamp(value, 0.0f, channelLimit<T>());
    }

    template<typename T>
    static std::vector<T> interpolate(const std::vector<T>& colors,
                                      std::size_t steps,
                                      ColorSpace colorSpace = ColorSpace::Lch,
                                      const std::vector<float>* positions = nullptr) {
        std::vector<T> result;
        if (steps == 0 || colors.empty()) {
            return result;
        }

        if (colors.size() == 1) {
            result.assign(steps, colors.front());
            return result;
        }

        std::vector<float> defaultPositions;
        const std::vector<float>* positionsToUse = positions;
        if (positions == nullptr || positions->size() != colors.size()) {
            defaultPositions.reserve(colors.size());
            for (std::size_t i = 0; i < colors.size(); ++i) {
                defaultPositions.push_back(static_cast<float>(i) / static_cast<float>(colors.size() - 1));
            }
            positionsToUse = &defaultPositions;
        }

        std::vector<std::pair<float, T>> colorPairs;
        colorPairs.reserve(colors.size());
        for (std::size_t i = 0; i < colors.size(); ++i) {
            colorPairs.emplace_back((*positionsToUse)[i], colors[i]);
        }
        std::sort(colorPairs.begin(), colorPairs.end(),
                  [](const std::pair<float, T>& a, const std::pair<float, T>& b) { return a.first < b.first; });

        if (steps == 1) {
            result.push_back(colorPairs.front().second);
            return result;
        }

        result.reserve(steps);
        for (std::size_t i = 0; i < steps; ++i) {
            const float pos = static_cast<float>(i) / static_cast<float>(steps - 1);

            if (pos <= colorPairs.front().first) {
                result.push_back(colorPairs.front().second);
                continue;
            }
            if (pos >= colorPairs.back().first) {
                result.push_back(colorPairs.back().second);
                continue;
            }

            auto right = std::lower_bound(
                colorPairs.begin(), colorPairs.end(), pos,
                [](const std::pair<float, T>& pair, float value) { return pair.first < value; });
            if (right == colorPairs.begin()) {
                result.push_back(right->second);
                continue;
            }

            const auto left = std::prev(right);
            const float start = left->first;
            const float end = right->first;

            if (std::abs(end - start) < std::numeric_limits<float>::epsilon()) {
                result.push_back(right->second);
                continue;
            }

            const float amount = clamp((pos - start) / (end - start), 0.0f, 1.0f);
            result.push_back(lerpColors(left->second, right->second, amount, colorSpace));
        }

        return result;
    }

    template<typename T>
    static std::vector<T> interpolate(const std::vector<T>& colors,
                                      int steps,
                                      int colorSpace,
                                      const std::vector<float>* positions = nullptr) {
        if (steps <= 0) {
            return {};
        }
        return interpolate(colors, static_cast<std::size_t>(steps), colorSpaceFromInt(colorSpace), positions);
    }

    template<typename T>
    static std::vector<T> interpolate(const std::vector<T>& colors,
                                      int steps,
                                      ColorSpace colorSpace = ColorSpace::Lch,
                                      const std::vector<float>* positions = nullptr) {
        if (steps <= 0) {
            return {};
        }
        return interpolate(colors, static_cast<std::size_t>(steps), colorSpace, positions);
    }

    template<typename T>
    static T rybRotate(const T& color, float angle) {
        const float hue = color.getHueAngle();
        float a = hue;

        for (std::size_t i = 0; i + 1 < kRybWheelSize; ++i) {
            const int x0 = RYB_WHEEL[i][0];
            int y0 = RYB_WHEEL[i][1];
            const int x1 = RYB_WHEEL[i + 1][0];
            int y1 = RYB_WHEEL[i + 1][1];

            if (y1 < y0) {
                y1 += 360;
            }
            if (y0 <= hue && hue <= y1) {
                a = x0 + static_cast<float>(x1 - x0) * (hue - static_cast<float>(y0)) /
                            static_cast<float>(y1 - y0);
                break;
            }
        }

        a = std::fmod(a + std::fmod(angle, 360.0f), 360.0f);
        if (a < 0.0f) {
            a += 360.0f;
        }

        float newHue = hue;
        for (std::size_t i = 0; i + 1 < kRybWheelSize; ++i) {
            const int x0 = RYB_WHEEL[i][0];
            int y0 = RYB_WHEEL[i][1];
            const int x1 = RYB_WHEEL[i + 1][0];
            int y1 = RYB_WHEEL[i + 1][1];

            if (y1 < y0) {
                y1 += 360;
            }
            if (x0 <= a && a <= x1) {
                newHue = y0 + static_cast<float>(y1 - y0) * (a - static_cast<float>(x0)) /
                                  static_cast<float>(x1 - x0);
                break;
            }
        }

        T rotated = color;
        rotated.setHue(clampChannel<T>((newHue / 360.0f) * channelLimit<T>()));
        return rotated;
    }

    template<typename T>
    static float diffRGB(const T& c1, const T& c2) {
        const float r = static_cast<float>(c1.r) - static_cast<float>(c2.r);
        const float g = static_cast<float>(c1.g) - static_cast<float>(c2.g);
        const float b = static_cast<float>(c1.b) - static_cast<float>(c2.b);
        return std::sqrt(r * r + g * g + b * b);
    }

    static float diffLab(const Vector3f& lab1, const Vector3f& lab2);

    template<typename T>
    static T lerpRGB(const T& c1, const T& c2, float amount) {
        T result = c1;
        return result.lerp(c2, amount);
    }

    template<typename T>
    static T lerpHSB(const T& c1, const T& c2, float amount) {
        const float limit = channelLimit<T>();
        const float h1 = c1.getHue();
        const float h2 = c2.getHue();

        const float dh12 = (h1 >= h2) ? (h1 - h2) : (limit - h2 + h1);
        const float dh21 = (h2 >= h1) ? (h2 - h1) : (limit - h1 + h2);

        float hue = (dh21 < dh12) ? (h1 + dh21 * amount) : (h1 - dh12 * amount);
        if (hue < 0.0f) {
            hue += limit;
        } else if (hue > limit) {
            hue -= limit;
        }

        const float invAmount = 1.0f - amount;
        const float sat = invAmount * c1.getSaturation() + amount * c2.getSaturation();
        const float bri = invAmount * c1.getBrightness() + amount * c2.getBrightness();
        return T::fromHsb(clampChannel<T>(hue), clampChannel<T>(sat), clampChannel<T>(bri));
    }

    template<typename T>
    static T lerpLch(const T& c1, const T& c2, float amount) {
        const Vector3f lch1 = toLch<T>(c1);
        const Vector3f lch2 = toLch<T>(c2);
        const float invAmount = 1.0f - amount;

        const float l = invAmount * lch1.x + amount * lch2.x;
        const float c = invAmount * lch1.y + amount * lch2.y;

        const float h1 = lch1.z;
        const float h2 = lch2.z;
        const float dh12 = (h1 >= h2) ? (h1 - h2) : (360.0f - h2 + h1);
        const float dh21 = (h2 >= h1) ? (h2 - h1) : (360.0f - h1 + h2);

        float h = (dh21 < dh12) ? (h1 + dh21 * amount) : (h1 - dh12 * amount);
        h = std::fmod(h, 360.0f);
        if (h < 0.0f) {
            h += 360.0f;
        }

        return fromLch<T>(Vector3f(l, c, h));
    }

    template<typename T>
    static T lerpColors(const T& c1,
                        const T& c2,
                        float amount,
                        ColorSpace colorSpace = ColorSpace::Lch) {
        switch (colorSpace) {
            case ColorSpace::Rgb:
                return lerpRGB(c1, c2, amount);
            case ColorSpace::Hsb:
                return lerpHSB(c1, c2, amount);
            case ColorSpace::Lch:
            default:
                return lerpLch(c1, c2, amount);
        }
    }

    template<typename T>
    static T lerpColors(const T& c1, const T& c2, float amount, int colorSpace) {
        return lerpColors(c1, c2, amount, colorSpaceFromInt(colorSpace));
    }

    template<typename T>
    static T fromXYZ(const Vector3f& xyz) {
        float r;
        float g;
        float b;
        xyzToRgb(xyz, r, g, b);

        const float limit = channelLimit<T>();
        return T(clampChannel<T>(r * limit), clampChannel<T>(g * limit), clampChannel<T>(b * limit));
    }

    template<typename T>
    static T fromLab(const Vector3f& lab) {
        return fromXYZ<T>(LabToXYZ(lab));
    }

    template<typename T>
    static T fromLch(const Vector3f& lch) {
        return fromXYZ<T>(LchToXYZ(lch));
    }

    template<typename T>
    static Vector3f toXYZ(const T& color) {
        const float limit = channelLimit<T>();
        if (limit <= 0.0f) {
            return Vector3f();
        }

        float r = clamp(static_cast<float>(color.r) / limit, 0.0f, 1.0f);
        float g = clamp(static_cast<float>(color.g) / limit, 0.0f, 1.0f);
        float b = clamp(static_cast<float>(color.b) / limit, 0.0f, 1.0f);

        if (r > 0.04045f) {
            r = std::pow((r + 0.055f) / 1.055f, 2.4f);
        } else {
            r /= 12.92f;
        }
        if (g > 0.04045f) {
            g = std::pow((g + 0.055f) / 1.055f, 2.4f);
        } else {
            g /= 12.92f;
        }
        if (b > 0.04045f) {
            b = std::pow((b + 0.055f) / 1.055f, 2.4f);
        } else {
            b /= 12.92f;
        }

        r *= 100.0f;
        g *= 100.0f;
        b *= 100.0f;

        const float x = r * 0.4124f + g * 0.3576f + b * 0.1805f;
        const float y = r * 0.2126f + g * 0.7152f + b * 0.0722f;
        const float z = r * 0.0193f + g * 0.1192f + b * 0.9505f;
        return Vector3f(x, y, z);
    }

    template<typename T>
    static Vector3f toLab(const T& color) {
        return XYZToLab(toXYZ<T>(color));
    }

    template<typename T>
    static Vector3f toLch(const T& color) {
        return XYZToLch(toXYZ<T>(color));
    }

    static Vector3f XYZToRGB(const Vector3f& xyz);
    static Vector3f XYZToLab(const Vector3f& xyz);
    static Vector3f XYZToLch(const Vector3f& xyz);
    static Vector3f LabToLch(const Vector3f& lab);
    static Vector3f LabToXYZ(const Vector3f& lab);
    static Vector3f LchToLab(const Vector3f& lch);
    static Vector3f LchToXYZ(const Vector3f& lch);

private:
    static constexpr float wX = 95.047f;
    static constexpr float wY = 100.000f;
    static constexpr float wZ = 108.883f;

    static float labInv(float x);
    static const std::array<std::array<int, 2>, kRybWheelSize> RYB_WHEEL;
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORUTIL_H_
