#include "ofApp.h"
#include <cmath>

/*
We used ChatGPT as a support resource throughout the development of the project,
mainly to clarify questions about specific lines of code, debug error messages,
and help us structure different features step by step, from the visual interface
and game states to the Arduino inputs and sound playback. All AI usage is documented
directly in the comments of our final source code.
However, it is important to emphasize that we maintained full control over the creative
and technical development process at all times. Rather than simply copying AI-generated
responses, we used them as a reference to better understand each part of the code,
evaluate different approaches, and build the game step by step. This allowed us to learn
throughout the process while ensuring that the final result reflected our own understanding,
effort, and artistic vision.
*/

//--------------------------------------------------------------
void ofApp::setup(){

	// Set the title of the broadcast window.
	ofSetWindowTitle("Break the Capitol");

	if (!titleFont.load("fonts/Pitviper Bold.ttf", 20)) {
		ofLogError() << "Could not load fonts/Pitviper Bold.ttf";
	}

	// Load the radio tracks in player order: yellow, green, blue.
	const std::string audioFiles[channelCount] = {
		"audio/channel1.wav",
		"audio/channel2.wav",
		"audio/channel3.flac"
	};

	for (int i = 0; i < channelCount; ++i) {
		if (!radio[i].load(audioFiles[i])) {
			ofLogError() << "Could not load " << audioFiles[i];
		}

		radio[i].setLoop(true);
		radio[i].setVolume(0.35f);

		// Load the static that plays while this channel waits.
		if (!radioStatic[i].load("audio/radiostatic.wav")) {
			ofLogError() << "Could not load audio/radiostatic.wav";
		}

		radioStatic[i].setLoop(true);
		radioStatic[i].setVolume(0.12f);
	}

	// Raise the blue channel to match the other tracks.
	radio[2].setVolume(0.60f);

	// Load the sound that plays once when a player loses a life.
	if (!errorBeep.load("audio/errorbeep.mp3")) {
		ofLogError() << "Could not load audio/errorbeep.mp3";
	}

	errorBeep.setLoop(false);
	errorBeep.setVolume(0.45f);

	// Load the game-over and victory sounds.
	if (!retrySound.load("audio/retry.wav")) {
		ofLogError() << "Could not load audio/retry.wav";
	}

	if (!turnOffSound.load("audio/turnoff.wav")) {
		ofLogError() << "Could not load audio/turnoff.wav";
	}

	retrySound.setLoop(false);
	turnOffSound.setLoop(false);
	retrySound.setVolume(0.50f);
	turnOffSound.setVolume(0.50f);

	// Wait for Firmata to initialize before configuring the pins.
	ofAddListener(ard.EInitialized, this, &ofApp::setupArduino);

	if (!ard.connect("COM3", 57600)) {
		ofLogError() << "Could not open COM3";
	}
}

void ofApp::startLevelAudio() {

	// Clear the previous level's audio before starting the new broadcast.
	stopLevelAudio();

	for (int i = 0; i < channelCount; ++i) {
		radio[i].setPosition(0.0f);
		radio[i].play();
	}
}

void ofApp::stopLevelAudio() {

	// Stop all radio tracks and static loops.
	for (int i = 0; i < channelCount; ++i) {
		radio[i].stop();
		radioStatic[i].stop();
	}
}

void ofApp::setupArduino(const int& version) {

	// Configure the button pins once Firmata is ready.
	ofRemoveListener(ard.EInitialized, this, &ofApp::setupArduino);

	for (int i = 0; i < channelCount; ++i) {
		ard.sendDigitalPinMode(buttonPins[i], ARD_INPUT_PULLUP);
	}

	arduinoReady = true;
	ofLogNotice() << "Arduino ready on COM3. Firmware version: " << version;
}

//--------------------------------------------------------------
void ofApp::update(){

	// Read the Arduino even when the game is on a menu screen.
	ard.update();

	if (arduinoReady) {
		const float inputTime = ofGetElapsedTimef();

		for (int i = 0; i < channelCount; ++i) {
			const int value = ard.getDigital(buttonPins[i]);

			if (value == ARD_LOW || value == ARD_HIGH) {
				const bool pressed = value == ARD_LOW;

				if (pressed != lastArduinoReading[i]) {
					lastArduinoReading[i] = pressed;
					arduinoChangedAt[i] = inputTime;
				}

				// Accept the change after 25 ms of a stable reading.
				if (pressed != stableArduinoPressed[i] && inputTime - arduinoChangedAt[i] >= 0.025f) {
					stableArduinoPressed[i] = pressed;
					ofLogNotice() << "Channel " << i + 1 << (pressed ? "pressed" : "released");
					setChannelButton(i, pressed);
				}
			}
		}
	}


	// Pause on the title and end screens.
	if (!gameStarted || gameOver || messageRevealed) {
		return;
	}

	const float now = ofGetElapsedTimef();

	// Wait for the next-level screen to finish.
	if (nextLevelUntil > 0.0f) {
		if (now < nextLevelUntil) {
			return;
		}

		nextLevelUntil = 0.0f;
		levelStartTime = now;

		startLevelAudio();
	}

	// Move the three signals with different starting positions.
	const float levelTime = now - levelStartTime;
	const float loopDuration = (level == 1) ? 3.0f : 2.0f;

	for (int i = 0; i < channelCount; ++i) {
		const float phaseOffset = static_cast<float>(i) / channelCount;

		signalPosition[i] = std::fmod(levelTime / loopDuration + phaseOffset, 1.0f);

		// Move the bombs on a separate loop in level three.
		if (level == 3) {
			bombPosition[i] = std::fmod(levelTime / 2.7f + phaseOffset + 0.35f, 1.0f);
		}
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

	const float middleY = ofGetHeight() * 0.5f;

	// Show the title and the instructions before a game starts.
	if (!gameStarted) {
		ofSetColor(226, 90, 80);

		const std::string title = "BREAK THE CAPITOL";
		const float titleY = middleY - 100.0f;

		if (titleFont.isLoaded()) {
			// Center the title using the width of the loaded font.
			const ofRectangle bounds = titleFont.getStringBoundingBox(title, 0, 0);
			const float titleX = (ofGetWidth() - bounds.width) * 0.5f - bounds.x;
			titleFont.drawString(title, titleX, titleY);
		} else {
			drawCenteredText(title, titleY);
		}

		ofSetColor(242, 239, 220);
		drawCenteredText("PRESS ANY BUTTON TO START", middleY - 52);
		drawCenteredText("Each player controls one channel.", middleY + 10);
		drawCenteredText("Press your button when the signal is in the blue zone.", middleY + 32);
		drawCenteredText("In level 3, wait until the bomb is outside the zone.", middleY + 54);
		drawCenteredText("A wrong press costs a life. Open all three channels to advance.", middleY + 76);
		return;
		
	}

	// Show the result and wait for a new press.
	if (gameOver || messageRevealed) {
		if (gameOver) {
			ofSetColor(226, 90, 80);
			drawCenteredText("GAME OVER", middleY - 36);
			ofSetColor(242, 239, 220);
			drawCenteredText("PRESS ANY BUTTON TO RESTART", middleY + 15);
		} else {
			ofSetColor(116, 244, 224);
			drawCenteredText("THE BROADCAST IS OURS", middleY - 60);
			drawCenteredText("YOU BROKE THE CAPITOL", middleY - 30);
			ofSetColor(242, 239, 220);
			drawCenteredText("WE ARE STILL HERE", middleY + 12);
			drawCenteredText("PRESS ANY BUTTON TO PLAY AGAIN", middleY + 55);
		}
		return;
	}

	// Show the upcoming level while the game is paused.
	if (nextLevelUntil > 0.0f) {
		const int secondsLeft = static_cast<int>(
			std::ceil(nextLevelUntil - ofGetElapsedTimef()));

		ofSetColor(116, 244, 224);
		drawCenteredText("NEXT LEVEL: " + ofToString(level), middleY - 18);

		ofSetColor(242, 239, 220);
		drawCenteredText("Starting in " + ofToString(secondsLeft), middleY + 20);
		return;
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

		ofFill();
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

		// Draw the bomb above the track at its current position.
		if (level == 3) {
			const float bombX = trackX + trackWidth * bombPosition[i];
			const float bombY = trackY - 12.0f;

			ofPushStyle();
			ofFill();

			// Mark the bomb's exact position on the track.
			ofSetColor(226, 90, 80);
			ofDrawLine(bombX, bombY + 6.0f, bombX, trackY + 7.0f);
			ofDrawCircle(bombX, bombY, 6.0f);

			// Add a small fuse to distinguish it from the signal.
			ofSetColor(250, 210, 80);
			ofDrawLine(bombX + 3.0f, bombY - 4.0f, bombX + 7.0f, bombY - 9.0f);
			ofDrawCircle(bombX + 7.0f, bombY - 9.0f, 1.5f);

			ofPopStyle();
		}

	}
}

void ofApp::drawCenteredText(const std::string& text, float y) {

	// Center one line of text using its bitmap bounds.
	const ofRectangle bounds = ofBitmapFont().getBoundingBox(text, 0, 0);
	const float x = (ofGetWidth() - bounds.width) * 0.5f - bounds.x;

	ofDrawBitmapString(text, x, y);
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
	ofPopStyle();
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
	else if (!gameStarted || gameOver || messageRevealed) {
		// Restart after a loss or a completed game.
		resetGame();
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
	if (buttonHeld[channel] == pressed) {
		return;
	}

	buttonHeld[channel] = pressed;

	// Only a new press can start a game or attempt to open a channel.
	if (!pressed) {
		return;
	}

	if (!gameStarted || gameOver || messageRevealed) {
		resetGame();
		return;
	}

	// Ignore gameplay presses during the transition or after a channel is open.
	if (nextLevelUntil > 0.0f || channelOpen[channel]) {
		return;
	}

	// Check the signal and the level-three hazard.
	const float position = signalPosition[channel];
	const bool insideZone = position >= zoneStart && position <= zoneEnd;
	const bool bombInsideZone = level == 3 && bombPosition[channel] >= zoneStart && bombPosition[channel] <= zoneEnd;

	// A wrong press costs one life and flashes the lost heart.
	if (!insideZone || bombInsideZone) {
		--lives[channel];

		// Restart the beep for each lost life.
		errorBeep.stop();
		errorBeep.play();

		const int lostHeart = lives[channel];
		heartFlashUntil[channel][lostHeart] = ofGetElapsedTimef() + 0.6f;

		if (lives[channel] <= 0) {
			gameOver = true;
			stopLevelAudio();
			retrySound.play();
		}
		return;
	}

	// Keep a successful channel open until the level ends.
	channelOpen[channel] = true;

	// Cut only the radio of the channel that was opened.
	radio[channel].stop();

	// Replace this channel's radio with static.
	radioStatic[channel].setPosition(0.0f);
	radioStatic[channel].play();

	if (channelOpen[0] && channelOpen[1] && channelOpen[2]) {
		if (level == 3) {
			stopLevelAudio();
			turnOffSound.play();
			messageRevealed = true;
		} else {
			++level;
			nextLevelUntil = ofGetElapsedTimef() + 5.0f;

			// Close all channels before the next level.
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

	// Enter the first level and clear any pending transition.
	gameStarted = true;
	nextLevelUntil = 0.0f;

	for (int i = 0; i < channelCount; ++i) {
		lives[i] = 3;
		channelOpen[i] = false;

		// Clear all three heart flashes for this player.
		for (int heart = 0; heart < 3; ++heart) {
			heartFlashUntil[i][heart] = 0.0f;
		}
	}

	// Stop any result sounds before starting a new game.
	errorBeep.stop();
	retrySound.stop();
	turnOffSound.stop();

	startLevelAudio();
}

//--------------------------------------------------------------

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
