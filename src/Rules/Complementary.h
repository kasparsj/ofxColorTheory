#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPLEMENTARY_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPLEMENTARY_H_

#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Complementary_ : public ColorWheelScheme_<T> {
public:
    Complementary_() : ColorWheelScheme_<T>() {}

    explicit Complementary_(const T& primaryColor) : ColorWheelScheme_<T>(primaryColor) {
        this->regenerate();
    }

    std::vector<T> interpolate(std::size_t steps,
                               ColorSpace colorSpace = ColorSpace::Lch,
                               const std::vector<float>* positions = nullptr) const override {
        if (colorSpace != ColorSpace::Lch || positions != nullptr) {
            return ColorScheme_<T>::interpolate(steps, colorSpace, positions);
        }
        return interpolateComplementary(steps, this->colors);
    }

    void generate() override {
        const float limit = this->limit();

        this->colors.push_back(this->primaryColor);

        T contrasting = this->primaryColor;
        this->colors.push_back(adjust(contrasting, 0.4f));

        T supporting = this->primaryColor;
        supporting.setBrightness(this->clampChannel(0.3f * limit + this->primaryColor.getBrightness()));
        supporting.setSaturation(
            this->clampChannel(0.1f * limit + this->primaryColor.getSaturation() * 0.3f));
        this->colors.push_back(supporting);

        const T complement = getComplement();

        T contrastingComplement = complement;
        this->colors.push_back(adjust(contrastingComplement, 0.3f));

        this->colors.push_back(complement);

        T supportingComplement = complement;
        supportingComplement.setBrightness(this->clampChannel(0.3f * limit + complement.getBrightness()));
        supportingComplement.setSaturation(this->clampChannel(0.1f * limit + complement.getSaturation() * 0.25f));
        this->colors.push_back(supportingComplement);
    }

private:
    std::vector<T> interpolateComplementary(std::size_t steps, const std::vector<T>& palette) const {
        std::vector<T> result;
        if (steps == 0 || palette.empty()) {
            return result;
        }

        if (palette.size() < 3) {
            return ColorUtil::interpolate(palette, steps, ColorSpace::Lch, nullptr);
        }

        const std::size_t primaryCount = palette.size();
        const std::size_t additional = (steps > primaryCount) ? (steps - primaryCount) : 0;
        const std::size_t each = static_cast<std::size_t>(
            std::ceil(static_cast<float>(additional) / static_cast<float>(primaryCount - 2)));
        const std::size_t primarySteps = std::min(primaryCount, steps);

        for (std::size_t i = 0; i < primarySteps; ++i) {
            result.push_back(palette.at(i));
            const std::size_t space = steps - result.size();

            if (i + 1 >= primarySteps || i == 2) {
                continue;
            }
            if (space <= (primarySteps - (i + 1))) {
                continue;
            }

            for (std::size_t j = 0; j < std::min(each, space); ++j) {
                const float amount = static_cast<float>(j + 1) / static_cast<float>(each + 1);
                result.push_back(ColorUtil::lerpLch(palette.at(i), palette.at(i + 1), amount));
            }
        }

        if (result.size() < steps) {
            result.resize(steps, palette.back());
        } else if (result.size() > steps) {
            result.resize(steps);
        }

        return result;
    }

    T adjust(T target, float threshold) const {
        const float limit = this->limit();
        if (target.getBrightness() > threshold * limit) {
            target.setBrightness(this->clampChannel(0.1f * limit + target.getBrightness() * 0.25f));
        } else {
            target.setBrightness(this->clampChannel(limit - target.getBrightness() * 0.25f));
        }
        return target;
    }

    T getComplement() const {
        return ColorUtil::rybRotate(this->primaryColor, 180.0f);
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPLEMENTARY_H_
