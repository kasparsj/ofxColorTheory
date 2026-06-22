#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORSCHEME_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORSCHEME_H_

#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include "ColorUtil.h"

namespace ofxColorTheory {

template<typename T>
class ColorScheme_ {
public:
    ColorScheme_() = default;
    explicit ColorScheme_(const std::vector<T>& initialColors) : colors(initialColors) {}
    virtual ~ColorScheme_() = default;

    std::vector<T>& getColors() noexcept {
        return colors;
    }

    const std::vector<T>& getColors() const noexcept {
        return colors;
    }

    T& getColor(std::size_t index) {
        ensureColors("getColor");
        return colors.at(index % colors.size());
    }

    const T& getColor(std::size_t index) const {
        ensureColors("getColor");
        return colors.at(index % colors.size());
    }

    T& getGeneratedColor(std::size_t index) {
        ensureColors("getGeneratedColor");
        if (colors.size() <= 1) {
            return colors.front();
        }
        return colors.at(1 + (index % (colors.size() - 1)));
    }

    const T& getGeneratedColor(std::size_t index) const {
        ensureColors("getGeneratedColor");
        if (colors.size() <= 1) {
            return colors.front();
        }
        return colors.at(1 + (index % (colors.size() - 1)));
    }

    virtual std::vector<T> interpolate(std::size_t steps,
                                       ColorSpace colorSpace = ColorSpace::Lch,
                                       const std::vector<float>* positions = nullptr) const {
        return ColorUtil::interpolate(colors, steps, colorSpace, positions);
    }

    std::vector<T> interpolate(int steps,
                               ColorSpace colorSpace = ColorSpace::Lch,
                               const std::vector<float>* positions = nullptr) const {
        if (steps <= 0) {
            return {};
        }
        return interpolate(static_cast<std::size_t>(steps), colorSpace, positions);
    }

    std::vector<T> interpolate(int steps,
                               int colorSpace,
                               const std::vector<float>* positions = nullptr) const {
        if (steps <= 0) {
            return {};
        }
        return interpolate(static_cast<std::size_t>(steps), colorSpaceFromInt(colorSpace), positions);
    }

protected:
    std::vector<T> colors;

private:
    void ensureColors(const char* caller) const {
        if (colors.empty()) {
            throw std::out_of_range(std::string("ColorScheme_::") + caller + " called on empty palette");
        }
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORSCHEME_H_
