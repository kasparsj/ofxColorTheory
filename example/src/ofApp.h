#pragma once

#include <memory>
#include <vector>

#include "ColorWheelSchemes.h"
#include "ofMain.h"
#include "ofxGui.h"

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void update() override;
    void draw() override;

    void keyPressed(int key) override;
    void keyReleased(int key) override;
    void mouseMoved(int x, int y) override;
    void mouseDragged(int x, int y, int button) override;
    void mousePressed(int x, int y, int button) override;
    void mouseReleased(int x, int y, int button) override;
    void mouseEntered(int x, int y) override;
    void mouseExited(int x, int y) override;
    void windowResized(int w, int h) override;
    void dragEvent(ofDragInfo dragInfo) override;
    void gotMessage(ofMessage msg) override;

private:
    void rebuildPalette();

    std::unique_ptr<ofxColorTheory::ColorWheelScheme_<ofColor>> scheme;
    std::vector<ofColor> colors;

    ofxPanel panel;
    ofParameterGroup group;
    ofParameter<ofColor> primaryColor;
    ofParameter<int> colorScheme;
    ofReadOnlyParameter<std::string, ofApp> colorSchemeName;
    ofParameter<int> colorSpace;
    ofReadOnlyParameter<std::string, ofApp> colorSpaceName;
    ofParameter<int> numColors;

    int activeSchemeIndex = -1;
    std::vector<std::string> colorSpaces = {"RGB", "HSB", "CIELCh"};
};
