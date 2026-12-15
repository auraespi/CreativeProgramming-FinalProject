#include "ofApp.h"
#include <cmath>

//--------------------------------------------------------------
void ofApp::setup(){

	// Set the title of the broadcast window.
	ofSetWindowTitle("Break the Capitol");
}

//--------------------------------------------------------------
void ofApp::update(){

	// Freeze the tracks when the game ends.
	if (gameOver || messageRevealed) {
		return;
	}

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

		// Show the three hearts for the player assigned to this channel.
		const float now = ofGetElapsedTimef();

		for (int heart =0; heart < 3; ++heart) {
			const bool hasLife = heart < lives[i];
			const float flashRemaining = heartFlashUntil[i][heart] - now;

			// Alternate between filled and empty while the flash is active.
			const bool flashOn = flashRemaining > 0.0f && static_cast<int>(flashRemaining * 12.0f) % 2 ==1;

			const float heartX = x + 23.0f + heart * 25.0f;
			drawHeart(heartX, panelY + 50.0f,hasLife || flashOn);
		}
		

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

void ofApp::drawHeart(float x, float y, bool filled) {

	// Restore the previous drawing style after drawing the heart.
	ofPushStyle();
	ofSetColor(226, 90, 80);

	if (filled) {
		ofFill();
	} else {
		ofNoFill();
	}

	// Trace a heart outline with sine and cosine.
	ofBeginShape();
	for (int i = 0; i < 40; ++i) {
		const float angle = TWO_PI * i / 40.0f;
		const float s = std::sin(angle);
		const float heartX = 16.0f * s * s * s;
		const float heartY = 13.0f * std::cos(angle) - 5.0f * std::cos(2.0f * angle) - 2.0f * std::cos(3.0f * angle) - std::cos(4.0f * angle);

		ofVertex(x + heartX * 0.52f, y - heartY * 0.52f);
	}
	ofEndShape(true);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

	// Restart after a loss or a completed game.
	if (key == 'r' || key == 'R') {
		if (gameOver || messageRevealed) {
			resetGame();
		}
		return;
	}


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

	// Ignore repeated events and track when each button is released.
	if (messageRevealed || buttonHeld[channel] == pressed) {
		return;
	}

	buttonHeld[channel] = pressed;

	// Check only new presses on channels that are still closed.
	if (!pressed || gameOver || messageRevealed || channelOpen[channel]) {
		return;
	}

	// Open the channel only if its signal is inside the blue zone.
	// A wrong press costs this player one life.
	const float position = signalPosition[channel];
	const bool insideZone = position >= zoneStart && position <= zoneEnd;

	if (!insideZone) {
		--lives[channel];

		// Flash the heart that was just lost
		const int lostHeart = lives[channel];
		heartFlashUntil[channel][lostHeart] = ofGetElapsedTimef() + 0.6f;

		if (lives[channel] == 0) {
			gameOver = true;
		}
		return;
	}

	// A successful press keeps the channel open for this level.
	channelOpen[channel] = true;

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

void ofApp::resetGame() {

	// Start a new game with three lives per player.
	level = 1;
	levelStartTime = ofGetElapsedTimef();
	messageRevealed = false;
	gameOver = false;

	for (int i = 0; i < channelCount; ++i) {
		lives[i] = 3;
		channelOpen[i] = false;

		// Clear all three heart flashes for this player.
		for (int heart = 0; heart < 3; ++heart) {
			heartFlashUntil[i][heart] = 0.0f;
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
