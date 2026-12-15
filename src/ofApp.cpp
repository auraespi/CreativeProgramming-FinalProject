#include "ofApp.h"
#include <cmath>

//--------------------------------------------------------------
void ofApp::setup(){

	// Set the title of the broadcast window.
	ofSetWindowTitle("Break the Capitol");
}

//--------------------------------------------------------------
void ofApp::update(){

	// Use a shorter signal cycle from level two onward.
	const float loopDuration = (level == 1) ? 3.0f : 2.0f;
	const float elapsedCycles = (ofGetElapsedTimef() - levelStartTime) / loopDuration;

	for (int i = 0; i < channelCount; ++i) {
		// Start each signal at a different point in the cycle.
		const float phaseOffset = static_cast<float>(i) / channelCount;
		signalPosition[i] = std::fmod(elapsedCycles + phaseOffset, 1.0f);
	}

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
	const float margin = ofGetWidth() * 0.06f;
	const float gap = ofGetWidth() * 0.025f;
	const float panelWidth = (ofGetWidth() - (margin * 2) - (gap * (channelCount - 1))) / channelCount;
	const float panelY = ofGetHeight() * 0.26f;
	const float panelHeight = ofGetHeight() * 0.48f;

	ofSetColor(226, 90, 80);
	ofDrawBitmapString("OFFICIAL SIGNAL", margin, panelY - 30.0f);

	// Display the current level above the middle channel.
	ofSetColor(242, 239, 220);
	ofDrawBitmapString("LEVEL " + ofToString(level) + " / 3", ofGetWidth() * 0.45f, panelY - 30.0f);

	// Match each channel with a key hint and a message fragment
	const std::string keyLabels[channelCount] = { "PLAYER YELLOW (A)", "PLAYER GREEN (G)", "PLAYER BLUE (spacebar)" };
	const std::string messageFragments[channelCount] = { "BREAK", "THE", "CAPITOL" };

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

		// Show the fragment only while its channel is open
		const float statusY = panelY + panelHeight * 0.35f;

		if (channelOpen[i]) {
			ofSetColor(116, 244, 224);
			ofDrawBitmapString(messageFragments[i], x + 14, statusY);
		}
		else {
			ofSetColor(226, 90, 80);
			ofDrawBitmapString("[ MUTED ]", x + 14, statusY);
		}

		ofSetColor(242, 239, 220);
		ofDrawBitmapString(keyLabels[i], x + 14, panelY + panelHeight - 22.0f);

		// Draw the track the signal will travel along.
		const float trackX = x + 14.0f;
		const float trackY = panelY + panelHeight * 0.72f;
		const float trackWidth = panelWidth - 28.0f;

		ofSetColor(41, 58, 66);
		ofDrawRectangle(trackX, trackY, trackWidth, 14.0f);

		// Draw the activation zone using the shared limits.
		ofSetColor(55, 107, 108);
		ofDrawRectangle(trackX + trackWidth * zoneStart, trackY, trackWidth * (zoneEnd - zoneStart), 14.0f);

		// Convert the signal's position from a fraction to pixels.
		const float position = signalPosition[i];
		const float signalX = trackX + trackWidth * position;

		// Make the signal brighter while it's inside the activation zone.
		if (position >= zoneStart && position <= zoneEnd) {
			ofSetColor(116, 244, 224);
		}
		else {
			ofSetColor(242, 239, 220);
		}

		ofDrawCircle(signalX, trackY + 7.0f, 5.0f);

	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

	// Use one key per channel for the keyboard prototype.
	if (key =='a'|| key == 'A') {
		setChannelButton(0, true);
	}
	else if (key == 'g' || key == 'G') {
		setChannelButton(1, true);
	}
	else if (key == ' ' || key == ' ') {
		setChannelButton(2, true);
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

	// Use one key per channel for the keyboard prototype.
	if (key == 'a' || key == 'A') {
		setChannelButton(0, false);
	}
	else if (key == 'g' || key == 'G') {
		setChannelButton(1, false);
	}
	else if (key == ' ' || key == ' ') {
		setChannelButton(2, false);
	}
}

void ofApp::setChannelButton(int channel, bool pressed) {

	// Ignore repeated key events from a key that is already held.
	if (messageRevealed || buttonHeld[channel] == pressed) {
		return;
	}

	buttonHeld[channel] = pressed;

	// Check only new presses on channels that are still closed.
	if (!pressed || channelOpen[channel]) {
		return;
	}

	// Open the channel only if its signal is inside the blue zone.
	const float position = signalPosition[channel];
	const bool insideZone = position >= zoneStart && position <= zoneEnd;

	if (!insideZone) {
		return;
	}
	channelOpen[channel] = pressed && insideZone;

	// Advance once every player has opened their channel.
	if (channelOpen[0] && channelOpen[1] && channelOpen[2]) {
		if (level == 3) {
			messageRevealed = true;
		} else {
			++level;
			levelStartTime = ofGetElapsedTimef();

			// Close all channels for the next level.
			for (int i = 0; i < channelCount; ++i) {
				channelOpen[i] = false;
			}
		}
	}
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
