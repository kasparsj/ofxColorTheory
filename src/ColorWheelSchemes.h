#ifndef PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEMES_H_
#define PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEMES_H_

#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <string_view>

#include "ColorWheelScheme.h"
#include "Rules/Analogous.h"
#include "Rules/Complementary.h"
#include "Rules/Compound.h"
#include "Rules/FlippedCompound.h"
#include "Rules/Monochrome.h"
#include "Rules/SplitComplementary.h"
#include "Rules/Tetrad.h"
#include "Rules/Triad.h"

namespace ofxColorTheory {

enum class ColorRule : int {
    Random = -1,
    Analogous = 0,
    Complementary = 1,
    SplitComplementary = 2,
    Compound = 3,
    FlippedCompound = 4,
    Monochrome = 5,
    Triad = 6,
    Tetrad = 7,
};

class BaseColorWheelSchemes {
public:
    inline static constexpr std::array<ColorRule, 8> RULES = {
        ColorRule::Analogous,
        ColorRule::Complementary,
        ColorRule::SplitComplementary,
        ColorRule::Compound,
        ColorRule::FlippedCompound,
        ColorRule::Monochrome,
        ColorRule::Triad,
        ColorRule::Tetrad,
    };

    inline static constexpr std::array<std::string_view, 8> NAMES = {
        "Analogous",
        "Complementary",
        "SplitComplementary",
        "Compound",
        "FlippedCompound",
        "Monochrome",
        "Triad",
        "Tetrad",
    };

    static constexpr std::size_t size() noexcept {
        return RULES.size();
    }

    static std::optional<std::size_t> indexOf(ColorRule rule) {
        const auto it = std::find(RULES.begin(), RULES.end(), rule);
        if (it == RULES.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(std::distance(RULES.begin(), it));
    }

    static std::optional<ColorRule> ruleAt(std::size_t index) {
        if (index >= RULES.size()) {
            return std::nullopt;
        }
        return RULES[index];
    }

    static std::string name(ColorRule rule) {
        const auto index = indexOf(rule);
        if (!index) {
            return {};
        }
        return std::string(NAMES[*index]);
    }

    static std::optional<ColorRule> ruleFromName(std::string_view name) {
        const std::string lower = toLower(name);
        if (lower == "random") {
            return ColorRule::Random;
        }
        for (std::size_t i = 0; i < NAMES.size(); ++i) {
            if (toLower(NAMES[i]) == lower) {
                return RULES[i];
            }
        }
        return std::nullopt;
    }

private:
    static std::string toLower(std::string_view value) {
        std::string lower(value.begin(), value.end());
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return lower;
    }
};

template<typename T>
class ColorWheelSchemes_ : public BaseColorWheelSchemes {
public:
    static std::size_t count() noexcept {
        return size();
    }

    static std::unique_ptr<ColorWheelScheme_<T>> random() {
        static thread_local std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<std::size_t> distrib(0, RULES.size() - 1);
        return make(RULES[distrib(gen)]);
    }

    static std::unique_ptr<ColorWheelScheme_<T>> make(ColorRule rule) {
        switch (rule) {
            case ColorRule::Random:
                return random();
            case ColorRule::Analogous:
                return std::make_unique<Analogous_<T>>();
            case ColorRule::Complementary:
                return std::make_unique<Complementary_<T>>();
            case ColorRule::SplitComplementary:
                return std::make_unique<SplitComplementary_<T>>();
            case ColorRule::Compound:
                return std::make_unique<Compound_<T>>();
            case ColorRule::FlippedCompound:
                return std::make_unique<FlippedCompound_<T>>();
            case ColorRule::Monochrome:
                return std::make_unique<Monochrome_<T>>();
            case ColorRule::Triad:
                return std::make_unique<Triad_<T>>();
            case ColorRule::Tetrad:
                return std::make_unique<Tetrad_<T>>();
            default:
                return nullptr;
        }
    }

    static std::unique_ptr<ColorWheelScheme_<T>> make(std::size_t index) {
        const auto rule = ruleAt(index);
        if (!rule) {
            return nullptr;
        }
        return make(*rule);
    }

    static std::unique_ptr<ColorWheelScheme_<T>> make(const std::string& name) {
        const auto rule = ruleFromName(name);
        if (!rule) {
            return nullptr;
        }
        return make(*rule);
    }

    // Backward compatible aliases.
    static std::unique_ptr<ColorWheelScheme_<T>> get(ColorRule rule) {
        return make(rule);
    }

    static std::unique_ptr<ColorWheelScheme_<T>> get(const std::string& name) {
        return make(name);
    }
};

}  // namespace ofxColorTheory

#endif  // PACKAGES_LIGHTGRAPH_VENDOR_OFXCOLORTHEORY_SRC_COLORWHEELSCHEMES_H_
