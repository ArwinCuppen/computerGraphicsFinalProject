#include "InputState.h"
#include "ShaderProgram.h"
#include "geometry.h"

// New modules included for procedural geometry and FPS camera
#include "ProceduralMesh.h"
#include "FPSCamera.h"


class Workshop2
{
public:
	Workshop2(InputState & inputstate);
	//setup data
	bool initialize();
	//called before each render, deltatime is in seconds
	void update(int width, int height, double deltatime);
	//render the scene
	void render();

private:
	InputState & inputstate;

	int width, height;

	Vector3 viewpoint, viewtarget;

	//two buffers to store our vertex data
	GLuint vertexbufferobject_position;
	GLuint vertexbufferobject_normal;

	ShaderProgram terrainshader;

	bool w_was_pressed = false; //for w keypress
	bool wireframeMode = false;

	float heightMultiplier = 1.0f; //for + and -
	std::vector<unsigned char> globaal_heightmap; // needed to make the changes in multiplier apply to everywhere

	//camera
	float cameraLeftRight;
	float cameraUpDown;

	// FPS Camera System (enhanced from existing approach)
	FPSCamera fpsCamera;
	FPSCamera::TreeConfig proceduralTreeConfig;

	Vector3 getTerrainVertex(std::vector<unsigned char> & heightmap, size_t x, size_t y);
	Vector3 getTerrainNormal(std::vector<unsigned char> & heightmap, size_t x, size_t y);
	bool loadTerrain();

	// Procedural mesh generation helpers
	std::vector<Vector3> proceduralPositions;
	std::vector<Vector3> proceduralNormals;

	// Water rendering setup
	GLuint waterVAO = 0;
	GLuint waterVBO = 0;
	int waterVertexCount = 0;

public:
	// Public accessors for cleanup functions in SDLApp
	GLuint getVertexBufferPosition() const { return vertexbufferobject_position; }
	GLuint getVertexBufferNormal() const { return vertexbufferobject_normal; }

	GLuint& getWaterVBO() { return waterVBO; }
	GLuint& getWaterVAO() { return waterVAO; }
	int getWaterVertexCount() const { return waterVertexCount; }
};
