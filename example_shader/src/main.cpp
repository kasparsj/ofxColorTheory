#include "ofMain.h"
#include "ColorWheelSchemes.h"

class PaletteShaderApp : public ofBaseApp {
public:
    void setup() override {
        ofSetVerticalSync(true);
        ofSetWindowTitle("ofxColorTheory Palette Shader");

        using namespace ofxColorTheory;
        auto scheme = ColorWheelSchemes_<ofColor>::make(ColorRule::Triad);
        scheme->setPrimaryColor(ofColor::orange);
        scheme->regenerate();
        const auto colors = scheme->interpolate(256, ColorSpace::Lch);

        ofPixels pixels;
        pixels.allocate(colors.size(), 1, OF_PIXELS_RGB);
        for (std::size_t x = 0; x < colors.size(); ++x) {
            pixels.setColor(x, 0, colors[x]);
        }

        // Use normalized coordinates with sampler2D, independent of the OF default.
        palette.allocate(pixels, false);
        palette.setTextureWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
        palette.setTextureMinMagFilter(GL_LINEAR, GL_LINEAR);

        quad.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
        quad.addVertex({-1.0f, -1.0f, 0.0f});
        quad.addVertex({ 1.0f, -1.0f, 0.0f});
        quad.addVertex({-1.0f,  1.0f, 0.0f});
        quad.addVertex({ 1.0f,  1.0f, 0.0f});
        if (shader.setupShaderFromFile(GL_VERTEX_SHADER, "shaders/palette.vert") &&
            shader.setupShaderFromFile(GL_FRAGMENT_SHADER, "shaders/palette.frag")) {
            shader.bindDefaults();
            shader.linkProgram();
            // ofShader::isLoaded() does not guarantee a successful link.
            glGetProgramiv(shader.getProgram(), GL_LINK_STATUS, &paletteProgramLinked);
        }
    }

    void draw() override {
        if (paletteProgramLinked != GL_TRUE) {
            ofBackground(20);
            ofDrawBitmapStringHighlight("Could not load shaders/palette. See the console.", 16, 24);
            return;
        }

        shader.begin();
        shader.setUniformTexture("palette", palette, 1);
        shader.setUniform1f("time", ofGetElapsedTimef());
        shader.setUniform1i("showBands", showBands);
        quad.draw();
        shader.end();

        ofDrawBitmapStringHighlight(showBands ? "Bands  |  Space to switch"
                                              : "Smooth  |  Space to switch",
                                    16, 24);
    }

    void keyPressed(ofKeyEventArgs& event) override {
        if (event.key == ' ' && !event.isRepeat) {
            showBands = !showBands;
        }
    }

private:
    ofShader shader;
    ofTexture palette;
    ofMesh quad;
    GLint paletteProgramLinked = GL_FALSE;
    bool showBands = false;
};

int main() {
    ofGLWindowSettings settings;
    settings.setGLVersion(3, 2);
    settings.setSize(960, 600);
    ofCreateWindow(settings);
    ofRunApp(new PaletteShaderApp());
}
