#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_SPLITCOMPLEMENTARY_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_SPLITCOMPLEMENTARY_H_

#pragma once

#include "../ColorWheelScheme.h"

namespace ofxColorTheory {

template<typename T>
class SplitComplementary_ : public ColorWheelScheme_<T> {
public:
    SplitComplementary_() : ColorWheelScheme_<T>() {}

    explicit SplitComplementary_(const T& primaryColor) : ColorWheelScheme_<T>(primaryColor) {
        this->regenerate();
    }

    void generate() override {
        const float limit = this->limit();
        const float bri = this->primaryColor.getBrightness() / limit;

        this->colors.push_back(this->primaryColor);

        T c1 = ColorUtil::rybRotate(this->primaryColor, 150.0f);
        T c2 = ColorUtil::rybRotate(this->primaryColor, 210.0f);

        c1.setBrightness(this->clampChannel((bri + 0.1f) * limit));
        c2.setBrightness(this->clampChannel((bri + 0.1f) * limit));

        this->colors.push_back(c1);
        this->colors.push_back(c2);
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_RULES_SPLITCOMPLEMENTARY_H_
