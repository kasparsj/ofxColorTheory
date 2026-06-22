#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPOUND_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPOUND_H_

#pragma once

#include <algorithm>

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class Compound_ : public ColorWheelScheme_<T> {
public:
    Compound_() : ColorWheelScheme_<T>() {}

    explicit Compound_(const T& primaryColor) : ColorWheelScheme_<T>(primaryColor) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        const float sat = this->primaryColor.getSaturation() / limit;
        const float bri = this->primaryColor.getBrightness() / limit;

        this->colors.push_back(this->primaryColor);

        T c1 = ColorUtil::rybRotate(this->primaryColor, 30.0f);
        c1.setBrightness(this->clampChannel(this->wrap(bri, 0.25f, 0.60f, 0.25f) * limit));
        this->colors.push_back(c1);

        T c2 = ColorUtil::rybRotate(this->primaryColor, 30.0f);
        c2.setBrightness(this->clampChannel(this->wrap(bri, 0.40f, 0.10f, 0.40f) * limit));
        c2.setSaturation(this->clampChannel(this->wrap(sat, 0.40f, 0.20f, 0.40f) * limit));
        this->colors.push_back(c2);

        T c3 = ColorUtil::rybRotate(this->primaryColor, 160.0f);
        c3.setBrightness(this->clampChannel(std::max(0.20f, bri) * limit));
        c3.setSaturation(this->clampChannel(this->wrap(sat, 0.25f, 0.10f, 0.25f) * limit));
        this->colors.push_back(c3);

        T c4 = ColorUtil::rybRotate(this->primaryColor, 150.0f);
        c4.setBrightness(this->clampChannel(this->wrap(bri, 0.30f, 0.60f, 0.30f) * limit));
        c4.setSaturation(this->clampChannel(this->wrap(sat, 0.10f, 0.80f, 0.10f) * limit));
        this->colors.push_back(c4);

        T c5 = ColorUtil::rybRotate(this->primaryColor, 150.0f);
        c5.setBrightness(this->clampChannel(this->wrap(bri, 0.40f, 0.20f, 0.40f) * limit));
        c5.setSaturation(this->clampChannel(this->wrap(sat, 0.10f, 0.80f, 0.10f) * limit));
        this->colors.push_back(c5);
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_COMPOUND_H_
