#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){

	// Set the title of the broadcast window.
	ofSetWindowTitle("Break the Capitol");
}

//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------
void ofApp::draw(){

	ofBackground(19, 28, 35);

	// Draw faint horizontal scan lines across the window.
	ofSetColor(29, 47, 54);
	for (int y = 0; y < ofGetHeight(); y += 6) {
		ofDrawLine(0, y, ofGetWidth(), y);
	}

	// Divide the available width into three evently spaced panels.
	const int channelCount = 3;
	const float margin = ofGetWidth() * 0.06f;
	const float gap = ofGetWidth() * 0.025f;
	const float panelWidth = (ofGetWidth() - (margin * 2) - (gap * (channelCount - 1))) / channelCount;
	const float panelY = ofGetHeight() * 0.26f;
	const float panelHeight = ofGetHeight() * 0.48f;

	ofSetColor(226, 90, 80);
	ofDrawBitmapString("OFFICIAL SIGNAL", margin, panelY - 30.0f);

	for (int i = 0; i < channelCount; ++i) {
		//Place each panel to the right of the previous one.
		const float x = margin + (panelWidth + gap) * i;

		//Draw the panel background and outline.
		ofFill();
		ofSetColor(19, 28, 35);
		ofDrawRectangle(x, panelY, panelWidth, panelHeight);

		ofNoFill();
		ofSetColor(58, 84, 92);
		ofDrawRectangle(x, panelY, panelWidth, panelHeight);
		ofFill();

		// Label the channel and show that it starts muted.
		ofSetColor(242, 239, 220);
		ofDrawBitmapString("CHANNEL 0" + ofToString(i + 1), x + 14, panelY + 25.0f);

		ofSetColor(226, 90, 80);
		ofDrawBitmapString("[ MUTED ]", x + 14, panelY + panelHeight * 0.45f);

		// Draw the track the signal will travel along.
		const float trackX = x + 14.0f;
		const float trackY = panelY + panelHeight * 0.72f;
		const float trackWidth = panelWidth - 28.0f;

		ofSetColor(41, 58, 66);
		ofDrawRectangle(trackX, trackY, trackWidth, 14.0f);

		// Mark the activation zone from 60% to 80% of the track.
		ofSetColor(55, 107, 108);
		ofDrawRectangle(trackX + trackWidth * 0.6f, trackY, trackWidth * 0.2f, 14.0f);

	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
