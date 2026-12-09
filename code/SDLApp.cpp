#include "libs.h"
#include "SDLApp.h"

// constructor van sdl app
SDLApp::SDLApp()
	: inputstate(),  // initialize first
	  program(inputstate),
	  screensurface(nullptr),
	  width(1000),
	  height(800),
	  mouseGrabbed(true)
{}

/* hoofd loop voor venster events en renderen */
void SDLApp::run()
{
	bool running = true;

	// if doesnt make window stop
	if (!createWindow())
		return;

	// if doesnt run clean up
	if (!program.initialize()) {
		cleanUp();
		return;
	}

	// time tic
	Uint32 lasttime = SDL_GetTicks();
	Uint32 newtime;

	// blijf updaten en tekenen tot gebruiker stopt
	while (running)
	{
		handleEvents(running);

		newtime = SDL_GetTicks();
		program.update(width, height, (newtime - lasttime) * 0.001);
		lasttime = newtime;

		program.render();

		SDL_GL_SwapBuffers();
	}

	cleanUp();
}

/* maak sdl scherm aan en start opengl context */
bool SDLApp::createWindow()
{
	// initialize sdl for opengl
	if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
        return false;
    }
	// buffers
	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	const SDL_VideoInfo* screenInfo = SDL_GetVideoInfo();
	// window size 
	if (screenInfo && screenInfo->current_w > 0 && screenInfo->current_h > 0)
	{
		width = std::min(screenInfo->current_w - 80, 1600);
		height = std::min(screenInfo->current_h - 80, 900);
	}
	else
	{
		width = 1280;
		height = 800;
	}
	SDL_WM_SetCaption("Computer Graphics Final Project", NULL);
	// set fullscreen windowed mode
	screensurface = SDL_SetVideoMode(width, height, 32, SDL_HWSURFACE | SDL_GL_DOUBLEBUFFER | SDL_OPENGL | SDL_RESIZABLE);
	if (screensurface == NULL)
	{
		return false;
	}

	// zet alle toets statussen op false
	for (int i = 0; i < SDLK_LAST; ++i)
	{
		inputstate.keyspress[i] = false;
		inputstate.keysdown[i] = false;
	}
	inputstate.mouseDX = 0;
	inputstate.mouseDY = 0;

	if (glewInit() != GLEW_OK)
	{
		return false;
	}

	// capture mouse for fps 
	// m to toggle
	SDL_ShowCursor(SDL_DISABLE);
	SDL_WM_GrabInput(SDL_GRAB_ON);
	SDL_WarpMouse(width / 2, height /2); // for mouse in middle of screen

	return true;
}

// maak muis weer vrij en sluit sdl netjes af
void SDLApp::cleanUp()
{

	SDL_WM_GrabInput(SDL_GRAB_OFF);
    SDL_ShowCursor(SDL_ENABLE);

	SDL_Quit();
}

/* lees toetsenbord en muis events uit */
void SDLApp::handleEvents(bool & running)
{
	// reset key press events
	for (int i = 0; i < SDLK_LAST; ++i)
		inputstate.keyspress[i] = false;

	// mouse pos init
	inputstate.mouseDX = 0;
	inputstate.mouseDY = 0;

	// click init
	inputstate.mouseLeftPress = false;

	SDL_Event sdlevent;
	// verwerk alle binnenkomende sdl events
	while(SDL_PollEvent(&sdlevent))
	{
		if (sdlevent.type == SDL_QUIT)
		{
			running = false;
		}
		else if (sdlevent.type == SDL_ACTIVEEVENT)
     	{
			if (sdlevent.active.gain == 1 && mouseGrabbed)
			{
				SDL_ShowCursor(SDL_DISABLE);
				SDL_WM_GrabInput(SDL_GRAB_ON);
				SDL_WarpMouse(width / 2, height / 2);
         	}
     	}
     	else if (sdlevent.type == SDL_MOUSEBUTTONDOWN)
     	{
        	if (mouseGrabbed)
        	{
				SDL_ShowCursor(SDL_DISABLE);
				SDL_WM_GrabInput(SDL_GRAB_ON);
				SDL_WarpMouse(width / 2, height / 2);
        	}
			if (sdlevent.button.button == SDL_BUTTON_LEFT)
			{
				inputstate.mouseLeftPress = true;
				inputstate.mouseLeftDown = true;
			}
    	}
		else if (sdlevent.type == SDL_MOUSEBUTTONUP)
		{
			if (sdlevent.button.button == SDL_BUTTON_LEFT)
				inputstate.mouseLeftDown = false;
		}
		else if (sdlevent.type == SDL_KEYDOWN)
		{
			if (sdlevent.key.keysym.sym == SDLK_ESCAPE)
			{
				running = false;
			}
			else if (sdlevent.key.keysym.sym == SDLK_m)
			{
				mouseGrabbed = !mouseGrabbed;
                SDL_ShowCursor(mouseGrabbed ? SDL_DISABLE : SDL_ENABLE);
                SDL_WM_GrabInput(mouseGrabbed ? SDL_GRAB_ON : SDL_GRAB_OFF);
				if (mouseGrabbed) {
					SDL_WarpMouse(width /2, height / 2);
				}
			}
			
			else
			{
				inputstate.keyspress[sdlevent.key.keysym.sym] = true;
				inputstate.keysdown[sdlevent.key.keysym.sym] = true;
			}
		}
		else if (sdlevent.type == SDL_KEYUP)
		{
			inputstate.keysdown[sdlevent.key.keysym.sym] = false;
		}
		else if (sdlevent.type == SDL_MOUSEMOTION)
		{
			if (mouseGrabbed)
			{
				int centerX = width / 2;
                int centerY = height / 2;

				if (sdlevent.motion.x == centerX && sdlevent.motion.y == centerY)
                    continue;

                inputstate.mouseDX += sdlevent.motion.x - centerX;
                inputstate.mouseDY += sdlevent.motion.y - centerY;

                SDL_WarpMouse(centerX, centerY);

			}
			
		}
		
		else if (sdlevent.type == SDL_VIDEORESIZE)
		{
			width = sdlevent.resize.w;
			height = sdlevent.resize.h;
		}
	}
}