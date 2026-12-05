#version 150

uniform sampler2D palette;
uniform float time;
uniform bool showBands;

in vec2 uv;
out vec4 fragColor;

void main() {
    float waves = sin(uv.x * 11.0 + uv.y * 5.0 + time)
                + sin(uv.y * 13.0 - uv.x * 4.0 - time * 0.8)
                + sin((uv.x + uv.y) * 9.0 + time * 0.6);
    float gray = clamp(0.5 + waves / 6.0, 0.0, 1.0);

    // The bottom strip shows the same lookup on a fixed grayscale ramp.
    float value = uv.y < 0.10 ? uv.x : gray;
    if (showBands) {
        const float bandCount = 6.0;
        float band = min(floor(value * bandCount), bandCount - 1.0);
        value = band / (bandCount - 1.0);
    }

    // Map 0 and 1 to the centers of the first and last texels.
    float width = float(textureSize(palette, 0).x);
    float u = (value * (width - 1.0) + 0.5) / width;
    fragColor = texture(palette, vec2(u, 0.5));
}
