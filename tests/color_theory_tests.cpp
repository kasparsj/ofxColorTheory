#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

#include "ColorWheelSchemes.h"

namespace {

struct TestColor {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;

    TestColor() = default;
    TestColor(float rValue, float gValue, float bValue) : r(rValue), g(gValue), b(bValue) {}

    static float limit() {
        return 255.0f;
    }

    static float clampChannel(float value) {
        return std::clamp(value, 0.0f, limit());
    }

    static float wrapHue(float hue) {
        const float max = limit();
        float wrapped = std::fmod(hue, max);
        if (wrapped < 0.0f) {
            wrapped += max;
        }
        return wrapped;
    }

    static TestColor fromHsb(float hue, float saturation, float brightness) {
        const float h = (wrapHue(hue) / limit()) * 360.0f;
        const float s = clampChannel(saturation) / limit();
        const float v = clampChannel(brightness) / limit();

        if (s <= 0.0f) {
            const float gray = v * limit();
            return TestColor(gray, gray, gray);
        }

        const float hh = h / 60.0f;
        const int i = static_cast<int>(std::floor(hh)) % 6;
        const float f = hh - std::floor(hh);
        const float p = v * (1.0f - s);
        const float q = v * (1.0f - s * f);
        const float t = v * (1.0f - s * (1.0f - f));

        float rr = 0.0f;
        float gg = 0.0f;
        float bb = 0.0f;

        switch (i) {
            case 0:
                rr = v;
                gg = t;
                bb = p;
                break;
            case 1:
                rr = q;
                gg = v;
                bb = p;
                break;
            case 2:
                rr = p;
                gg = v;
                bb = t;
                break;
            case 3:
                rr = p;
                gg = q;
                bb = v;
                break;
            case 4:
                rr = t;
                gg = p;
                bb = v;
                break;
            case 5:
            default:
                rr = v;
                gg = p;
                bb = q;
                break;
        }

        return TestColor(rr * limit(), gg * limit(), bb * limit());
    }

    void toHsb(float& hue, float& saturation, float& brightness) const {
        const float rr = clampChannel(r) / limit();
        const float gg = clampChannel(g) / limit();
        const float bb = clampChannel(b) / limit();

        const float max = std::max(rr, std::max(gg, bb));
        const float min = std::min(rr, std::min(gg, bb));
        const float delta = max - min;

        brightness = max * limit();
        saturation = (max <= 0.0f) ? 0.0f : (delta / max) * limit();

        if (delta <= 0.0f) {
            hue = 0.0f;
            return;
        }

        float hueDegrees;
        if (max == rr) {
            hueDegrees = 60.0f * std::fmod(((gg - bb) / delta), 6.0f);
        } else if (max == gg) {
            hueDegrees = 60.0f * (((bb - rr) / delta) + 2.0f);
        } else {
            hueDegrees = 60.0f * (((rr - gg) / delta) + 4.0f);
        }
        if (hueDegrees < 0.0f) {
            hueDegrees += 360.0f;
        }

        hue = (hueDegrees / 360.0f) * limit();
    }

    float getHue() const {
        float hue = 0.0f;
        float saturation = 0.0f;
        float brightness = 0.0f;
        toHsb(hue, saturation, brightness);
        return hue;
    }

    float getHueAngle() const {
        return (getHue() / limit()) * 360.0f;
    }

    float getSaturation() const {
        float hue = 0.0f;
        float saturation = 0.0f;
        float brightness = 0.0f;
        toHsb(hue, saturation, brightness);
        return saturation;
    }

    float getBrightness() const {
        float hue = 0.0f;
        float saturation = 0.0f;
        float brightness = 0.0f;
        toHsb(hue, saturation, brightness);
        return brightness;
    }

    void setHue(float hue) {
        *this = fromHsb(hue, getSaturation(), getBrightness());
    }

    void setSaturation(float saturation) {
        *this = fromHsb(getHue(), saturation, getBrightness());
    }

    void setBrightness(float brightness) {
        *this = fromHsb(getHue(), getSaturation(), brightness);
    }

    TestColor& lerp(const TestColor& other, float amount) {
        const float clamped = std::clamp(amount, 0.0f, 1.0f);
        r = r + (other.r - r) * clamped;
        g = g + (other.g - g) * clamped;
        b = b + (other.b - b) * clamped;
        return *this;
    }

    bool approxEquals(const TestColor& other, float tolerance = 0.01f) const {
        return std::abs(r - other.r) <= tolerance && std::abs(g - other.g) <= tolerance &&
               std::abs(b - other.b) <= tolerance;
    }
};

void expectInRange(const TestColor& c) {
    assert(c.r >= 0.0f && c.r <= TestColor::limit());
    assert(c.g >= 0.0f && c.g <= TestColor::limit());
    assert(c.b >= 0.0f && c.b <= TestColor::limit());
    assert(!std::isnan(c.r));
    assert(!std::isnan(c.g));
    assert(!std::isnan(c.b));
}

void testInterpolateEdgeCases() {
    std::vector<TestColor> empty;
    const auto outEmpty = ofxColorTheory::ColorUtil::interpolate(empty, std::size_t{32}, ofxColorTheory::ColorSpace::Lch);
    assert(outEmpty.empty());

    std::vector<TestColor> single = {TestColor(12.0f, 34.0f, 56.0f)};
    const auto outSingle = ofxColorTheory::ColorUtil::interpolate(single, std::size_t{4}, ofxColorTheory::ColorSpace::Lch);
    assert(outSingle.size() == 4);
    for (const auto& c : outSingle) {
        assert(c.approxEquals(single[0]));
    }

    std::vector<TestColor> colors = {
        TestColor(255.0f, 0.0f, 0.0f),
        TestColor(0.0f, 255.0f, 0.0f),
        TestColor(0.0f, 0.0f, 255.0f),
    };
    std::vector<float> positions = {0.0f, 0.0f, 1.0f};
    const auto duplicate = ofxColorTheory::ColorUtil::interpolate(colors, std::size_t{11}, ofxColorTheory::ColorSpace::Lch, &positions);
    assert(duplicate.size() == 11);
    for (const auto& c : duplicate) {
        expectInRange(c);
    }
}

void testRoundTripConversions() {
    const TestColor source(20.0f, 120.0f, 200.0f);

    const auto xyz = ofxColorTheory::ColorUtil::toXYZ(source);
    const auto back = ofxColorTheory::ColorUtil::fromXYZ<TestColor>(xyz);
    assert(ofxColorTheory::ColorUtil::diffRGB(source, back) < 5.0f);

    const auto lch = ofxColorTheory::ColorUtil::toLch(source);
    const auto backFromLch = ofxColorTheory::ColorUtil::fromLch<TestColor>(lch);
    assert(ofxColorTheory::ColorUtil::diffRGB(source, backFromLch) < 5.0f);

    const auto rgbNorm = ofxColorTheory::ColorUtil::XYZToRGB(xyz);
    assert(rgbNorm.x >= 0.0f && rgbNorm.x <= 1.0f);
    assert(rgbNorm.y >= 0.0f && rgbNorm.y <= 1.0f);
    assert(rgbNorm.z >= 0.0f && rgbNorm.z <= 1.0f);
}

void testSchemeFactoriesAndInvariants() {
    using ofxColorTheory::ColorRule;
    using ofxColorTheory::ColorWheelSchemes_;

    const std::vector<ColorRule> rules = {
        ColorRule::Analogous,
        ColorRule::Complementary,
        ColorRule::SplitComplementary,
        ColorRule::Compound,
        ColorRule::FlippedCompound,
        ColorRule::Monochrome,
        ColorRule::Triad,
        ColorRule::Tetrad,
    };

    const std::vector<std::size_t> expectedSizes = {4, 6, 3, 6, 6, 5, 3, 4};
    const TestColor primary(140.0f, 80.0f, 200.0f);

    for (std::size_t i = 0; i < rules.size(); ++i) {
        auto scheme = ColorWheelSchemes_<TestColor>::make(rules[i]);
        assert(scheme != nullptr);

        scheme->setPrimaryColor(primary);
        scheme->regenerate();

        const auto& palette = scheme->getColors();
        assert(palette.size() == expectedSizes[i]);
        for (const auto& c : palette) {
            expectInRange(c);
        }

        const auto generated = scheme->interpolate(std::size_t{32}, ofxColorTheory::ColorSpace::Lch);
        assert(generated.size() == 32);
        for (const auto& c : generated) {
            expectInRange(c);
        }
    }

    auto first = ColorWheelSchemes_<TestColor>::make(ColorRule::Triad);
    auto second = ColorWheelSchemes_<TestColor>::make(ColorRule::Triad);
    assert(first != nullptr && second != nullptr);

    const TestColor primaryA(255.0f, 0.0f, 0.0f);
    const TestColor primaryB(0.0f, 255.0f, 0.0f);

    first->setPrimaryColor(primaryA);
    first->regenerate();

    second->setPrimaryColor(primaryB);
    second->regenerate();

    assert(first->getPrimaryColor().approxEquals(primaryA));
    assert(second->getPrimaryColor().approxEquals(primaryB));
    assert(!first->getColors().at(0).approxEquals(second->getColors().at(0), 0.5f));
}

void testComplementaryPolymorphicOverride() {
    std::unique_ptr<ofxColorTheory::ColorScheme_<TestColor>> scheme =
        std::make_unique<ofxColorTheory::Complementary_<TestColor>>(TestColor(180.0f, 40.0f, 60.0f));

    const auto palette = scheme->interpolate(std::size_t{17}, ofxColorTheory::ColorSpace::Lch);
    assert(palette.size() == 17);
    for (const auto& c : palette) {
        expectInRange(c);
    }
}

}  // namespace

int main() {
    testInterpolateEdgeCases();
    testRoundTripConversions();
    testSchemeFactoriesAndInvariants();
    testComplementaryPolymorphicOverride();

    std::cout << "All color theory tests passed.\n";
    return 0;
}
