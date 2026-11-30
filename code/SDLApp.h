#ifndef SDLAPP_H
#define SDLAPP_H

#include "Scene.h"
 
class SDLApp
{
public:
	SDLApp();
	void run();

private:
	InputState inputstate;
	Scene program;

	// SDL_Surface * screensurface;

	//window size
	SDL_Surface * screensurface; // fit to screen!
	int width, height;
	bool mouseGrabbed; //checker
	
	bool createWindow();
	void cleanUp();

	// void cleanupGLResources();  // Cleanup OpenGL resources before quitting
	void handleEvents(bool & running);
};


#endif