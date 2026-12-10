# computerGraphicsFinalProject
My final project for the course Computer Graphics where I will make sort of a video game from scratch using OpenGL

## Compile and run:
Use the Makefile supplied. Run commands in order:

cd code/
make
./game

## To play:
On start up press 'M' to unlock mouse, press play, then lock mouse again with 'M'.
Walk around pick up the sword with 'F' and then slice trees!



## Core engine files
main.cpp: Entry point for SDLApp
libs.h: standard libraries
InputState.h: Keyboard and mouse input movements
SDLApp.h & SDLApp.cpp MAth library with Vector2, Vector3, Vector4, and Matrix 4
ShaderProgram.h & ShaderProgram.cpp: reads and compiles .vs and .fs GLSL files.

## Active scene filesa (Game World)
Scene.h /Scene.cpp: Main scene class. Loads heightmap.raw, manages the fps camera (maybe place fps in different file?)
terrain.vs / terrain.fs: vertex and fragent shaders for rendering
heightmap.raw: 513×513 grayscale terrain heightmap.
Makefile: Build script compiling the core and scene .cpp files into the Workshop2 executable.



### TODO:
- ~~include header guards to scene.h and inputstate and include to inputstate.h~~
- ~~stick mouse to middle of screen~~
- ~~make a settings page and add screen settings and maybe controlss?~~
- ~~add concepts from slides with shading and rendering of images~~
- ~~add trees~~
    - ~~Make trees different on every generation via a binary tree randomization (got the idea in class)~~
- ~~add river~~
- a~~dd reflection of river~~
- ~~add shading to trees and falling leaves? ~~

## updates:
- added blin-Phong specular lighting, 
- added water



## sources: 
https://www.cosmiclearn.com/opengl/blending.php
