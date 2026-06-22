#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEME_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEME_H_

#pragma once

#include "ColorScheme.h"

namespace ofxColorTheory {

template<typename T>
class ColorWheelScheme_ : public ColorScheme_<T> {
public:
    ColorWheelScheme_() = default;
    explicit ColorWheelScheme_(const T& primaryColorValue) : primaryColor(primaryColorValue) {}
    ~ColorWheelScheme_() override = default;

    const T& getPrimaryColor() const noexcept {
        return primaryColor;
    }

    void setPrimaryColor(const T& value) {
        primaryColor = value;
    }

    static float wrap(float x, float min, float threshold, float plus) {
        if (x - min < threshold) {
            return x + plus;
        }
        return x - min;
    }

    virtual void generate() = 0;

    void regenerate() {
        this->colors.clear();
        generate();
    }

protected:
    float limit() const {
        return ColorUtil::channelLimit<T>();
    }

    float clampChannel(float value) const {
        return ColorUtil::clampChannel<T>(value);
    }

    T primaryColor{};
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEME_H_
