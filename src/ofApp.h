#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

	private:
		// Store each signal's position as a fraction of its track.
		static constexpr int channelCount = 3;
		static constexpr float zoneStart = 0.6f;
		static constexpr float zoneEnd = 0.8f;

		float signalPosition[channelCount] = {};

		// Store one bomb position per channel.
		float bombPosition[channelCount] = {};

		// Track whether each button is held and whether its channel is open.
		bool buttonHeld[channelCount] = {};
		bool channelOpen[channelCount] = {};

		// Read one physical button per channel.
		ofArduino ard;
		bool arduinoReady = false;
		const int buttonPins[channelCount] = { 10, 11, 12 };

		// Store one radio player per channel.
		ofSoundPlayer radio[channelCount];

		// Give each channel its own static player.
		ofSoundPlayer radioStatic[channelCount];

		// Play a short sound when a player loses a life.
		ofSoundPlayer errorBeep;

		// Play a different sound for each game result.
		ofSoundPlayer retrySound;
		ofSoundPlayer turnOffSound;

		void startLevelAudio();
		void stopLevelAudio();

		// Wait for each mechanical button to settle before using its state.
		bool lastArduinoReading[channelCount] = {};
		bool stableArduinoPressed[channelCount] = {};
		float arduinoChangedAt[channelCount] = {};

		void setupArduino(const int & version);

		// Keep the final message visible after the last level.
		bool messageRevealed = false;

		// Store the current level and when it started.
		int level = 1;
		float levelStartTime = 0.0f;

		// Wait for a button before starting the first game.
		bool gameStarted = false;

		// Keep the next-level screen visible until this time.
		float nextLevelUntil = 0.0f;
		void drawCenteredText(const std::string & text, float y);

		// Store the font used on the title screen.
		ofTrueTypeFont titleFont;

		// Keep each player's lives across all three levels.
		int lives[channelCount] = { 3, 3, 3 };
		bool gameOver = false;

		void resetGame();

		// Store when each lost heart should stop flashing.
		float heartFlashUntil[channelCount][3] = {};

		void drawHeart(float x, float y, bool filled);

		void setChannelButton(int channel, bool pressed);
};
