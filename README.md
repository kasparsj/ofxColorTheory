# ofxColorTheory

![](ofxColorTheory.gif)

`ofxColorTheory` started as an openFrameworks addon, but the core library is generic C++ and can be used without openFrameworks.

## What It Does

Generates color palettes from classic color-theory rules:

- Analogous
- Complementary
- SplitComplementary
- Compound
- FlippedCompound
- Monochrome
- Tetrad
- Triad

Interpolation supports RGB, HSB, and CIELCh (`ColorSpace::Rgb`, `ColorSpace::Hsb`, `ColorSpace::Lch`).

## Use With Plain C++ (No openFrameworks)

The library is template-based and works with any color type `T` that provides the required interface.

### Required Interface For `T`

Your color type must provide:

- `static float limit()`
- channels: `r`, `g`, `b`
- `float getHue() const`
- `float getHueAngle() const` (degrees 0..360)
- `float getSaturation() const`
- `float getBrightness() const`
- `void setHue(float)`
- `void setSaturation(float)`
- `void setBrightness(float)`
- `static T fromHsb(float hue, float sat, float bri)`
- `T& lerp(const T& other, float amt)`

A complete reference implementation is in [tests/color_theory_tests.cpp](tests/color_theory_tests.cpp).

### Minimal Usage

```cpp
#include "ColorWheelSchemes.h"

int main() {
    auto scheme = ofxColorTheory::ColorWheelSchemes_<MyColor>::make(ofxColorTheory::ColorRule::Triad);
    scheme->setPrimaryColor(MyColor(/* ... */));
    scheme->regenerate();

    auto palette = scheme->interpolate(64, ofxColorTheory::ColorSpace::Lch);
}
```

### C++-Only Example In This Repo

A full standalone example (custom color type + palette generation + console output) is available at:

[examples/cpp_only/main.cpp](examples/cpp_only/main.cpp)

Build and run it:

```bash
cd examples/cpp_only
make run
```

### Build (Plain C++)

```bash
c++ -std=c++17 -I./src your_app.cpp src/ColorUtil.cpp -o your_app
```

## Use With openFrameworks

```cpp
#include "ColorWheelSchemes.h"

auto scheme = ofxColorTheory::ColorWheelSchemes_<ofColor>::make(ofxColorTheory::ColorRule::Triad);
scheme->setPrimaryColor(ofColor::orange);
scheme->regenerate();

std::vector<ofColor> palette = scheme->interpolate(64, ofxColorTheory::ColorSpace::Lch);
```

### Native Shader Example

[example_shader](example_shader/) generates a Triad palette in C++, uploads it
as a 256 × 1 texture, and uses it to colorize an animated grayscale field.
Press **Space** to switch between smooth blending and six crisp bands. The
strip at the bottom shows the same palette lookup on a fixed grayscale ramp.

Build and run with a desktop openFrameworks installation, OpenGL 3.2, and
an openFrameworks Makefile toolchain configured for C++17 or later.
From the addon checkout, set `OF_ROOT` to the absolute path of that installation.
When the checkout is under `openFrameworks/addons/ofxColorTheory`, omit the
`OF_ROOT` argument.

```bash
make -C example_shader OF_ROOT=/path/to/openFrameworks Release
make -C example_shader OF_ROOT=/path/to/openFrameworks RunRelease
```

## API Notes

- Factory returns fresh instances (`std::unique_ptr`) to avoid shared mutable state.
- Use `ColorWheelSchemes_<T>::make(...)`.
- `ColorScheme_` and `ColorWheelScheme_` have virtual destructors and checked accessors.
- Integer color-space constants remain for compatibility, but `ColorSpace` is preferred.

## Tests

Standalone C++ smoke tests (no openFrameworks required):

```bash
cd tests
make run
```
