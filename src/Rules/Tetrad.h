#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TETRAD_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TETRAD_H_

#pragma once

#include <algorithm>

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Tetrad_ : public ColorWheelScheme_<T> {
public:
    Tetrad_(float angle = 90.0f, bool alt = false) : ColorWheelScheme_<T>(), angle(angle), alt(alt) {}

    Tetrad_(const T& primaryColor, float angle = 90.0f, bool alt = false)
        : ColorWheelScheme_<T>(primaryColor), angle(angle), alt(alt) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        const float bri = this->primaryColor.getBrightness() / limit;

        this->colors.push_back(this->primaryColor);

        T c1 = ColorUtil::rybRotate(this->primaryColor, angle);
        if (!alt) {
            if (bri < 0.5f) {
                c1.setBrightness(this->clampChannel((bri + 0.2f) * limit));
            } else {
                c1.setBrightness(this->clampChannel((bri - 0.2f) * limit));
            }
        } else {
            const float multiplier = (0.5f - bri) / 0.5f;
            c1.setBrightness(this->clampChannel((bri + std::clamp(0.2f * multiplier, -0.2f, 0.2f)) * limit));
        }
        this->colors.push_back(c1);

        T c2 = ColorUtil::rybRotate(this->primaryColor, angle * 2.0f);
        if (!alt) {
            if (bri > 0.5f) {
                c2.setBrightness(this->clampChannel((bri + 0.1f) * limit));
            } else {
                c2.setBrightness(this->clampChannel((bri - 0.1f) * limit));
            }
        } else {
            const float multiplier = (0.5f - bri) / 0.5f;
            c2.setBrightness(this->clampChannel((bri + std::clamp(0.1f * multiplier, -0.1f, 0.1f)) * limit));
        }
        this->colors.push_back(c2);

        T c3 = ColorUtil::rybRotate(this->primaryColor, angle * 3.0f);
        c3.setBrightness(this->clampChannel((bri + 0.1f) * limit));
        this->colors.push_back(c3);
    }

private:
    float angle;
    bool alt;
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TETRAD_H_
