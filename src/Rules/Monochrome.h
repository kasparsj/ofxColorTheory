#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_MONOCHROME_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_MONOCHROME_H_

#pragma once

#include <algorithm>

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Monochrome_ : public ColorWheelScheme_<T> {
public:
    Monochrome_() : ColorWheelScheme_<T>() {}

    explicit Monochrome_(const T& primaryColor) : ColorWheelScheme_<T>(primaryColor) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        const float sat = this->primaryColor.getSaturation() / limit;
        const float bri = this->primaryColor.getBrightness() / limit;

        this->colors.push_back(this->primaryColor);

        T c1 = this->primaryColor;
        c1.setBrightness(this->clampChannel(this->wrap(bri, 0.50f, 0.20f, 0.30f) * limit));
        c1.setSaturation(this->clampChannel(this->wrap(sat, 0.30f, 0.10f, 0.20f) * limit));
        this->colors.push_back(c1);

        T c2 = this->primaryColor;
        c2.setBrightness(this->clampChannel(this->wrap(bri, 0.20f, 0.20f, 0.60f) * limit));
        this->colors.push_back(c2);

        T c3 = this->primaryColor;
        c3.setBrightness(this->clampChannel(
            std::max(0.20f * limit, this->primaryColor.getBrightness() + (limit - this->primaryColor.getBrightness()) * 0.2f)));
        c3.setSaturation(this->clampChannel(this->wrap(sat, 0.30f, 0.10f, 0.30f) * limit));
        this->colors.push_back(c3);

        T c4 = this->primaryColor;
        c4.setBrightness(this->clampChannel(this->wrap(bri, 0.50f, 0.20f, 0.30f) * limit));
        this->colors.push_back(c4);
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_MONOCHROME_H_
