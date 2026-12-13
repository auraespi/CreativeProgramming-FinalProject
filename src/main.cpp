#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main( ){

	// Create a window for the broadcast
	ofGLWindowSettings settings;
	settings.setSize(1024, 768);
	settings.windowMode = OF_WINDOW; 

	auto window = ofCreateWindow(settings);

	// Start the app and run the openFrameworks even loop
	ofRunApp(window, std::make_shared<ofApp>());
	ofRunMainLoop();

}
