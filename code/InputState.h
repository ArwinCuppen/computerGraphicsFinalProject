#ifndef INPUTSTATE_H
#define INPUTSTATE_H


#include <SDL/SDL.h>

struct InputState
{
	//values for keys are in the form SDLK_a or SDLK_UP
	//keys that were pressed this frame
	bool keyspress[SDLK_LAST];
	//keys that are being held down
	bool keysdown[SDLK_LAST];

	//mouse movement
	int mouseDX;
	int mouseDY;
}; 

#endif