#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TRIAD_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TRIAD_H_

#pragma once

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Triad_ : public ColorWheelScheme_<T> {
public:
    explicit Triad_(float angle = 90.0f) : ColorWheelScheme_<T>(), angle(angle) {}

    Triad_(const T& primaryColor, float angle = 90.0f) : ColorWheelScheme_<T>(primaryColor), angle(angle) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        const float bri = this->primaryColor.getBrightness() / limit;

        this->colors.push_back(this->primaryColor);

        T c1 = ColorUtil::rybRotate(this->primaryColor, angle);
        c1.setBrightness(this->clampChannel((bri + 0.1f) * limit));
        this->colors.push_back(c1);

        T c2 = ColorUtil::rybRotate(this->primaryColor, -angle);
        c2.setBrightness(this->clampChannel((bri + 0.1f) * limit));
        this->colors.push_back(c2);
    }

private:
    float angle;
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_TRIAD_H_
