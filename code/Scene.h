#ifndef SCENE_H
#define SCENE_H

#include "InputState.h"
#include "ShaderProgram.h"
#include "geometry.h"
#include "mesh.h"

// New modules included for procedural geometry and FPS camera
//#include "ProceduralMesh.h"
#include <vector>


class Scene
{
public:
	Scene(InputState & inputstate);
	//setup data
	bool initialize();
	//called before each render, deltatime is in seconds
	void update(int width, int height, double deltatime);
	//render the scene
	void render();

private:
	InputState & inputstate; //inputs
	int width, height; //windwo

	//camera state ; yaw pitch most common namings
	Vector3 viewpoint, viewtarget;
	float cameraYaw; // omhoog laag
	float cameraPitch; // links rechts
	float eyeHeight; //viewpoint



	//terrain buffers
	//two buffers to store our vertex data
	GLuint vertexbufferobject_position;
	GLuint vertexbufferobject_normal;
	std::vector<unsigned char> globaal_heightmap; // needed to make the changes in multiplier apply to everywhere
	float heightMultiplier = 1.0f; //for + and -
	


	// sun state & buffer
	Vector3 sunPosition;
    Vector3 sunIntensity;
    //GLuint sunVBO;
	float sunAngle;
	

	// bool w_was_pressed = false; //for w keypress
	bool wireframeMode = false;
	
	// terrain code
	Vector3 getTerrainVertex(std::vector<unsigned char> & heightmap, size_t x, size_t y);
	Vector3 getTerrainNormal(std::vector<unsigned char> & heightmap, size_t x, size_t y);
	ShaderProgram terrainshader;//terrainshader
	float getTerrainHeightAt(float worldX, float worldY) const;
    void rebuildTerrainBuffers();
	bool loadTerrain();
	// void initSunMesh();

	// // Procedural mesh generation helpers
	// std::vector<Vector3> proceduralPositions;
	// std::vector<Vector3> proceduralNormals;

	// // Water rendering setup
	// GLuint waterVAO = 0;
	// GLuint waterVBO = 0;
	// int waterVertexCount = 0;


	Mesh sunMesh;
	Mesh testBox;
	Mesh testCylinder;

public:
	// Public accessors for cleanup functions in SDLApp
	// GLuint getVertexBufferPosition() const { return vertexbufferobject_position; }
	// GLuint getVertexBufferNormal() const { return vertexbufferobject_normal; }

	// GLuint& getWaterVBO() { return waterVBO; }
	// GLuint& getWaterVAO() { return waterVAO; }
	// int getWaterVertexCount() const { return waterVertexCount; }
};

#endif