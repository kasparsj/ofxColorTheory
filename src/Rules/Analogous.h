#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_ANALOGOUS_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_ANALOGOUS_H_

#pragma once

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Analogous_ : public ColorWheelScheme_<T> {
public:
    Analogous_(float angle = 10.0f, float contrast = 25.0f)
        : ColorWheelScheme_<T>(), angle(angle), contrast(contrast) {}

    Analogous_(const T& primaryColor, float angle = 10.0f, float contrast = 25.0f)
        : ColorWheelScheme_<T>(primaryColor), angle(angle), contrast(contrast) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        constexpr float offsets[4][2] = {{1.0f, 2.2f}, {2.0f, 1.0f}, {-1.0f, -0.5f}, {-2.0f, 1.0f}};

        for (const auto& offset : offsets) {
            const float angleFactor = offset[0];
            const float contrastFactor = offset[1];

            T newColor = ColorUtil::rybRotate(this->primaryColor, angle * angleFactor);
            const float threshold = 0.44f - contrastFactor * 0.1f;
            const float candidate = this->primaryColor.getBrightness() / limit - (contrast / 100.0f) * contrastFactor;
            const float brightness = (candidate < threshold) ? (threshold * limit) : (candidate * limit);

            newColor.setBrightness(this->clampChannel(brightness));
            newColor.setSaturation(this->clampChannel(newColor.getSaturation() - 0.05f * limit));
            this->colors.push_back(newColor);
        }
    }

private:
    float angle;
    float contrast;
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_ANALOGOUS_H_
