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

	//use this for procedural generation
	// creating a grid and tile
	static const int GRID_SIZE = 256;
    static constexpr float TILE_SIZE = 2.0f; //2x256
	static constexpr float WATER_LEVEL = 0.25f;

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
	std::vector<float> heightfield;
	// std::vector<unsigned char> globaal_heightmap; // needed to make the changes in multiplier apply to everywhere
	// float heightMultiplier = 1.0f; //for + and -
	
	//river buffer
	GLuint waterVBO;
	GLsizei waterVertexCount;

	// sun state & buffer and time
	Vector3 sunPosition;
    Vector3 sunIntensity;
    //GLuint sunVBO;
	float sunAngle;
	float elapsedTime;
	
	ShaderProgram terrainshader;//terrainshader
	ShaderProgram watershader;
	// bool w_was_pressed = false; //for w keypress
	bool wireframeMode = false;
	
	// terrain code
	

	Mesh sunMesh;
	Mesh forestMesh;

	float getRiverCenterY(float worldX) const;
    float computeProceduralHeight(float worldX, float worldY) const;
    Vector3 getTerrainVertex(size_t x, size_t y) const;
    Vector3 getTerrainNormal(size_t x, size_t y) const;
    float getTerrainHeightAt(float worldX, float worldY) const;
    void generateRollingHills();
	void generateRiver();
    void generateForest();
	// void initSunMesh();

	// // Procedural mesh generation helpers
	// std::vector<Vector3> proceduralPositions;
	// std::vector<Vector3> proceduralNormals;

	// // Water rendering setup
	// GLuint waterVAO = 0;
	// GLuint waterVBO = 0;
	// int waterVertexCount = 0;

public:
	// Public accessors for cleanup functions in SDLApp
	// GLuint getVertexBufferPosition() const { return vertexbufferobject_position; }
	// GLuint getVertexBufferNormal() const { return vertexbufferobject_normal; }

	// GLuint& getWaterVBO() { return waterVBO; }
	// GLuint& getWaterVAO() { return waterVAO; }
	// int getWaterVertexCount() const { return waterVertexCount; }
};

#endif