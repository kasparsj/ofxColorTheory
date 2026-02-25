#include "ofApp.h"

namespace {

std::string schemeNameFromIndex(int index) {
    const auto rule = ofxColorTheory::BaseColorWheelSchemes::ruleAt(static_cast<std::size_t>(index));
    if (!rule) {
        return "Unknown";
    }
    return ofxColorTheory::BaseColorWheelSchemes::name(*rule);
}

}  // namespace

//--------------------------------------------------------------
void ofApp::setup() {
    group.setName("Color Theory");
    group.add(primaryColor.set("Primary Color", ofColor::magenta));
    group.add(colorScheme.set(
        "Color Scheme", 6, 0, static_cast<int>(ofxColorTheory::ColorWheelSchemes_<ofColor>::count() - 1)));
    group.add(colorSchemeName);
    group.add(colorSpace.set("Color Space", 2, 0, 2));
    group.add(colorSpaceName);
    group.add(numColors.set("Num Colors", 256, 1, 256));

    panel.setup();
    panel.add(group);

    colorSchemeName.set(schemeNameFromIndex(colorScheme.get()));
    colorSpaceName.set(colorSpaces.at(colorSpace.get()));
    rebuildPalette();
}

//--------------------------------------------------------------
void ofApp::update() {
    const std::string newSchemeName = schemeNameFromIndex(colorScheme.get());
    const std::string newSpace = colorSpaces.at(colorSpace.get());
    const ofColor newColor = primaryColor.get();
    const int newCount = numColors.get();

    const bool needsRebuild = (scheme == nullptr) || (activeSchemeIndex != colorScheme.get()) ||
                              (colorSchemeName.get() != newSchemeName) || (colorSpaceName.get() != newSpace) ||
                              (scheme->getPrimaryColor() != newColor) ||
                              (static_cast<int>(colors.size()) != newCount);
    if (!needsRebuild) {
        return;
    }

    colorSchemeName.set(newSchemeName);
    colorSpaceName.set(newSpace);
    rebuildPalette();
}

//--------------------------------------------------------------
void ofApp::draw() {
    ofPushStyle();
    if (!colors.empty()) {
        const float width = ofGetWidth() / static_cast<float>(colors.size());
        for (std::size_t i = 0; i < colors.size(); ++i) {
            ofSetColor(colors[i]);
            ofFill();
            ofDrawRectangle(width * static_cast<float>(i), 0.0f, width, static_cast<float>(ofGetHeight()));
        }
    }
    ofPopStyle();

    panel.draw();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
    const int maxRules = static_cast<int>(ofxColorTheory::ColorWheelSchemes_<ofColor>::count());
    if (key >= '1' && key < '1' + maxRules) {
        colorScheme.set(key - '1');
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {
    (void)key;
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {
    (void)x;
    (void)y;
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {
    (void)x;
    (void)y;
    (void)button;
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {
    (void)x;
    (void)y;
    (void)button;
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
    (void)x;
    (void)y;
    (void)button;
}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {
    (void)x;
    (void)y;
}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {
    (void)x;
    (void)y;
}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {
    (void)w;
    (void)h;
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {
    (void)msg;
}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {
    (void)dragInfo;
}

void ofApp::rebuildPalette() {
    const int selectedIndex = colorScheme.get();
    if (scheme == nullptr || selectedIndex != activeSchemeIndex) {
        scheme = ofxColorTheory::ColorWheelSchemes_<ofColor>::make(static_cast<std::size_t>(selectedIndex));
        activeSchemeIndex = selectedIndex;
    }

    if (!scheme) {
        colors.clear();
        return;
    }

    scheme->setPrimaryColor(primaryColor.get());
    scheme->regenerate();
    colors = scheme->interpolate(static_cast<std::size_t>(numColors.get()),
                                 ofxColorTheory::colorSpaceFromInt(colorSpace.get()));
}
