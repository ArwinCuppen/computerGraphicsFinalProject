#include "libs.h"
#include "SDLApp.h"



SDLApp::SDLApp()
	: inputstate(),  // Initialize first
	  program(inputstate),
	  screensurface(nullptr),
	  width(1000),
	  height(800),
	  mouseGrabbed(true)
{}

void SDLApp::run()
{
	bool running = true;

	//if doesnt make window stop
	if (!createWindow())
		return;

	//if doesnt run clean up
	if (!program.initialize()) {
		cleanUp();
		return;
	}

	//time tic
	Uint32 lasttime = SDL_GetTicks();
	Uint32 newtime;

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

bool SDLApp::createWindow()
{
	//initialize SDL for OpenGL
	if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
        return false;
    }

	const SDL_VideoInfo* screenInfo = SDL_GetVideoInfo();
	//window size 
	width = screenInfo->current_w - 10;
	height = screenInfo->current_h - 10;
	//set fullscreen windowed mode
	screensurface = SDL_SetVideoMode(width, height, 32, SDL_HWSURFACE | SDL_GL_DOUBLEBUFFER | SDL_OPENGL | SDL_RESIZABLE);

	// truee full screen mode for settings page.
	// screensurface = SDL_SetVideoMode(width, height, 32, SDL_HWSURFACE | SDL_GL_DOUBLEBUFFER | SDL_OPENGL | SDL_FULLSCREEN);

	for (int i = 0; i < SDLK_LAST; ++i)
	{
		inputstate.keyspress[i] = false;
		inputstate.keysdown[i] = false;
	}
	inputstate.mouseDX = 0;
	inputstate.mouseDY = 0;

	//set depth buffer to 24 bits for better precision
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	//set window title
	SDL_WM_SetCaption("Computer Graphics Final Project", NULL);
 
	//create a window
	if((screensurface = SDL_SetVideoMode(width, height, 32, SDL_HWSURFACE | SDL_GL_DOUBLEBUFFER | SDL_OPENGL | SDL_RESIZABLE)) == NULL)
	{
        return false;
    }

	if (glewInit() != GLEW_OK)
	{
		return false;
	}

	// capture mouse for fps 
	// m to toggle
	SDL_ShowCursor(SDL_DISABLE);
	SDL_WM_GrabInput(SDL_GRAB_ON);
	SDL_WarpMouse(width / 2, height /2); //for mouse in middle of screen

	return true;
}

void SDLApp::cleanUp()
{

	SDL_WM_GrabInput(SDL_GRAB_OFF);
    SDL_ShowCursor(SDL_ENABLE);
	// Clean up OpenGL resources before quitting
	// cleanupGLResources();

	SDL_Quit();
}

void SDLApp::handleEvents(bool & running)
{
	//reset key press events
	for (int i = 0; i < SDLK_LAST; ++i)
		inputstate.keyspress[i] = false;

	inputstate.mouseDX = 0;
	inputstate.mouseDY = 0;

	SDL_Event sdlevent;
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

// void SDLApp::cleanupGLResources()
// {
// 	// Cleanup OpenGL resources for procedural meshes
// 	GLuint posBuffer = program.getVertexBufferPosition();
// 	GLuint normBuffer = program.getVertexBufferNormal();

// 	if (posBuffer != 0) {
// 		glBindBuffer(GL_ARRAY_BUFFER, posBuffer);
// 		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
// 	}

// 	if (normBuffer != 0) {
// 		glBindBuffer(GL_ARRAY_BUFFER, normBuffer);
// 		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
// 	}

// 	// Cleanup water VAO/VBO if they exist
// 	// GLuint& waterVBO = program.getWaterVBO();
// 	// GLuint& waterVAO = program.getWaterVAO();

// 	// if (waterVBO != 0) {
// 	// 	glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
// 	// 	glDeleteBuffers(1, &waterVBO);
// 	// 	waterVBO = 0;
// 	// }

// 	// if (waterVAO != 0) {
// 	// 	glDeleteVertexArrays(1, &waterVAO);
// 	// 	waterVAO = 0;
// 	// }
// }
