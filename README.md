ofxColorTheory is an openFrameworks addon for generating and interpolating palettes based on color-theory rules.

Supported schemes:

- Analogous
- Complementary
- SplitComplementary
- Compound
- FlippedCompound
- Monochrome
- Tetrad
- Triad

Interpolation supports RGB, HSB, and CIELCh (`ColorSpace::Rgb`, `ColorSpace::Hsb`, `ColorSpace::Lch`).

## Usage

```cpp
#include "ColorWheelSchemes.h"

using namespace ofxColorTheory;

auto scheme = ColorWheelSchemes_<ofColor>::make(ColorRule::Triad);
scheme->setPrimaryColor(ofColor::orange);
scheme->regenerate();

std::vector<ofColor> palette = scheme->interpolate(64, ColorSpace::Lch);
```

## API Notes

- Scheme factory now returns fresh instances (`std::unique_ptr`) to avoid shared mutable state.
- Use `ColorWheelSchemes_<T>::make(...)` instead of static `SCHEMES` storage.
- `ColorScheme_` and `ColorWheelScheme_` now use safe/checked accessors and virtual destructors.
- Integer color-space constants are still available for compatibility, but `ColorSpace` is preferred.

## Tests

A standalone C++ smoke test suite is included under `tests/`.

```bash
cd tests
make run
```

![](ofxColorTheory.gif)
