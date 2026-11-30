#include "libs.h"
#include "Scene.h"
#include <algorithm>

// Initialize procedural geometry arrays
// static const int TERRAIN_WIDTH = 512;
// static const int TERRAIN_HEIGHT = 512;

Scene::Scene(InputState & inputstate) 
: inputstate(inputstate),
	width(800),
	height(600),
	cameraYaw(0.0f),
	cameraPitch(-0.1f),
	eyeHeight(6.0f),
	vertexbufferobject_position(0),
	vertexbufferobject_normal(0),
	heightMultiplier(0.0f), // 0.0f = flat grass to start; press '+' for mountains
    sunAngle(0.35f),
	wireframeMode(false)
{}

bool Scene::initialize()
{
	//attempt to load our terrain data
	if (!loadTerrain())
		return false;

	if (!terrainshader.loadShaderProgram("terrain"))
	{
		std::cout << terrainshader.getErrorMessage() << std::endl;
		return false;
	}

	//enable depth testing and set to "Less or Equal" mode
	//only pixels that are closer or equally close are shown
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

	// Initialize FPS Camera system with enhanced approach
	// fpsCamera = FPSCamera(width, height);

	// Set initial viewpoint position 
	viewpoint = Vector3(-120.0f, 0.0f, eyeHeight);  // Y locked to ground level
	cameraYaw = 0.0f;
	cameraPitch = -0.1f;
	Vector3 forward(
		cos(cameraPitch) * cos(cameraYaw),
		cos(cameraPitch) * sin(cameraYaw),
		sin(cameraPitch)
	);

	viewtarget = viewpoint + forward;
	sunPosition = Vector3(250.0f, 200.0f, 180.0f);
	sunIntensity = Vector3(1.0f, 0.98f, 0.9f);
	// initSunMesh();

    //send to mesh.cpp
    sunMesh = Mesh::createBox(36.0f, 36.0f, 36.0f, Vector3(1.0f, 0.95f, 0.65f));
    sunMesh.setUnlit(true);

    testBox = Mesh::createBox(20.0f, 20.0f, 25.0f, Vector3(0.75f, 0.75f, 0.78f));
    testCylinder = Mesh::createCylinder(10.0f, 35.0f, 24, Vector3(0.75f, 0.75f, 0.78f));

	return true;
}

// void Scene::generateProceduralTrees(int treeCount)
// {
// 	for (int i = 0; i < treeCount; ++i) {
// 		float x = -200.0f + static_cast<float>(i) * 30.0f;  // Space trees along X axis
// 		float z = 150.0f + sin(static_cast<float>(i)) * 50.0f;  // Add some Z variation

// 		ProceduralTree::generate(
// 			proceduralPositions, proceduralNormals,
// 			x, z,                          // Position on XZ plane (Y will be set to ground level)
// 			0.3f + sin(static_cast<float>(i) * M_PI / treeCount) * 0.2f,  // Varying trunk radius
// 			4.0f + cos(static_cast<float>(i) * M_PI / treeCount) * 1.5f,  // Varying trunk height
// 			3,                             // Three foliage layers for pine-like trees
// 			2.5f                          // Foliage spread (cone shape)
// 		);
// 	}
// }

void Scene::update(int width, int height, double deltatime)
{
	this->width = width;
	this->height = height;
	float dt = static_cast<float>(deltatime);


 	// bool w_is_pressed = inputstate.keysdown[SDLK_w];
	// bool rougher = inputstate.keysdown[SDLK_PLUS];
	// bool smoother = inputstate.keysdown[SDLK_MINUS];

	//for now change to wireframe mode with p, idk if handy.
	if (inputstate.keyspress[SDLK_p]) {
		wireframeMode = !wireframeMode;
	}

	// Height multiplier adjustments for terrain visualization
	bool terrainChanged = false;
	if (inputstate.keysdown[SDLK_PLUS] || inputstate.keysdown[SDLK_EQUALS]) {
		heightMultiplier += 5.0f * dt;
		terrainChanged = true;
	}
	if (inputstate.keysdown[SDLK_MINUS] || inputstate.keysdown[SDLK_UNDERSCORE]) {
		heightMultiplier -= 5.0f * dt;
		terrainChanged = true;
	}

    if (terrainChanged)
        rebuildTerrainBuffers();

    // --- 1. FPS Camera Look (Mouse + Q/E keys) ---
    float mouseSensitivity = 0.002f;
    cameraYaw += inputstate.mouseDX * mouseSensitivity;
    cameraPitch += inputstate.mouseDY * mouseSensitivity;

    float keyTurnSpeed = 2.0f * dt;
    if (inputstate.keysdown[SDLK_q]) cameraYaw += keyTurnSpeed;
    if (inputstate.keysdown[SDLK_e]) cameraYaw -= keyTurnSpeed;

    // Clamp pitch so camera cannot flip upside-down (+/- 85 degrees)
    const float maxPitch = 1.48f;
    cameraPitch = std::clamp(cameraPitch, -maxPitch, maxPitch);

    // --- 2. FPS Movement (Arrow Keys + WASD) ---
    // Horizontal forward/right vectors on the XY ground plane
    Vector3 flatForward(cos(cameraYaw), sin(cameraYaw), 0.0f);
    Vector3 right(sin(cameraYaw), -cos(cameraYaw), 0.0f);

    float moveSpeed = 80.0f * dt;

    if (inputstate.keysdown[SDLK_UP] || inputstate.keysdown[SDLK_w])
        viewpoint += flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_DOWN] || inputstate.keysdown[SDLK_s])
        viewpoint -= flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_RIGHT] || inputstate.keysdown[SDLK_d])
        viewpoint += right * moveSpeed;
    if (inputstate.keysdown[SDLK_LEFT] || inputstate.keysdown[SDLK_a])
        viewpoint -= right * moveSpeed;

    // Optional vertical movement (Space = up, Left Shift = down)
    if (inputstate.keysdown[SDLK_SPACE])
        viewpoint.z() += moveSpeed;
    if (inputstate.keysdown[SDLK_LSHIFT])
        viewpoint.z() -= moveSpeed;

    // Keep player within terrain bounds [-255, 255]
    viewpoint.x() = std::clamp(viewpoint.x(), -255.0f, 255.0f);
    viewpoint.y() = std::clamp(viewpoint.y(), -255.0f, 255.0f);

    // --- 3. Floor Collision (Cannot go through the terrain) ---
    float floorZ = getTerrainHeightAt(viewpoint.x(), viewpoint.y()) + eyeHeight;
    if (viewpoint.z() < floorZ)
        viewpoint.z() = floorZ;

    // Update look target from yaw and pitch
    Vector3 lookDir(
        cos(cameraPitch) * cos(cameraYaw),
        cos(cameraPitch) * sin(cameraYaw),
        sin(cameraPitch)
    );
    viewtarget = viewpoint + lookDir;

    // sunPosition.x() += dt * 5.0f + sunPosition.x();
    // sunPosition.y() += dt * 5.0f + sunPosition.y();
    // sunPosition.x() += dt * 1.0f;
    // sunPosition.y() += dt * 1.0f;
    
    float orbitSpeed = 0.25f; 
    sunAngle += orbitSpeed * dt;

    float orbitRadius = 400.0f;
    sunPosition.x() = orbitRadius * cos(sunAngle);
    sunPosition.y() = 80.0f;
    sunPosition.z() = orbitRadius * sin(sunAngle);

    // sunHeight is +1.0 at noon, 0.0 at sunrise/sunset, and negative at night
    float sunHeight = sin(sunAngle);
    float dayFactor = std::clamp(sunHeight, 0.0f, 1.0f);

    // Smoothly scale light from dim blue night to warm bright noon (never using +=)
    
    sunIntensity = Vector3(
        0.15f + 0.85f * dayFactor,
        0.15f + 0.80f * dayFactor,
        0.25f + 0.65f * dayFactor
    );

}

void Scene::render()
{
    glViewport(0, 0, width, height);

    Matrix4 modelviewmatrix = Matrix4::lookAtMatrix(
        viewpoint,
        viewtarget,
        Vector3(0.0f, 0.0f, 1.0f)
    );
    Matrix4 projectionmatrix = Matrix4::perspectiveMatrix(
        (float)M_PI_4,
        (float)width / (float)height,
        1.0f,
        10000.0f
    );

    // Sky blue background
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLuint prog = terrainshader.getProgram();
    glUseProgram(prog);

    glUniformMatrix4fv(glGetUniformLocation(prog, "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
    glUniformMatrix4fv(glGetUniformLocation(prog, "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
    glUniform3f(glGetUniformLocation(prog, "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());
    glUniform3f(glGetUniformLocation(prog, "light_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());
    glUniform3f(glGetUniformLocation(prog, "light_intensity"), sunIntensity.x(), sunIntensity.y(), sunIntensity.z());
    //glUniform3f(glGetUniformLocation(prog, "sun_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());


    if (wireframeMode)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // 1. Draw Terrain
    // glUniform1i(glGetUniformLocation(prog, "is_sun"), 0);
glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
	glUniform3f(glGetUniformLocation(prog, "object_color"), 0.22f, 0.58f, 0.18f);
	glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);

	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glDrawArrays(GL_TRIANGLES, 0, 512 * 512 * 6);

	// 2. Draw Box, Cylinder, and Sun
	testBox.setPosition(Vector3(-40.0f, -25.0f, getTerrainHeightAt(-40.0f, -25.0f)));
	testBox.draw(prog);

	testCylinder.setPosition(Vector3(-40.0f, 25.0f, getTerrainHeightAt(-40.0f, 25.0f)));
	testCylinder.draw(prog);

	sunMesh.setPosition(sunPosition);
	sunMesh.draw(prog);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);
}

float Scene::getTerrainHeightAt(float worldX, float worldY) const
{
    if (globaal_heightmap.empty())
        return 0.0f;

    float gx = std::clamp(worldX + 256.0f, 0.0f, 512.0f);
    float gy = std::clamp(256.0f - worldY, 0.0f, 512.0f);

    size_t x0 = static_cast<size_t>(gx);
    size_t y0 = static_cast<size_t>(gy);
    size_t x1 = std::min(x0 + 1, static_cast<size_t>(512));
    size_t y1 = std::min(y0 + 1, static_cast<size_t>(512));

    float tx = gx - static_cast<float>(x0);
    float ty = gy - static_cast<float>(y0);

    float h00 = globaal_heightmap[y0 * 513 + x0] * heightMultiplier;
    float h10 = globaal_heightmap[y0 * 513 + x1] * heightMultiplier;
    float h01 = globaal_heightmap[y1 * 513 + x0] * heightMultiplier;
    float h11 = globaal_heightmap[y1 * 513 + x1] * heightMultiplier;

    float h0 = h00 * (1.0f - tx) + h10 * tx;
    float h1 = h01 * (1.0f - tx) + h11 * tx;
    return h0 * (1.0f - ty) + h1 * ty;
}

Vector3 Scene::getTerrainVertex(std::vector<unsigned char> & heightmap, size_t x, size_t y)
{
    float height = heightmap[y * 513 + x] * heightMultiplier;
    return Vector3(x - 256.0f, 256.0f - y, height);
}

Vector3 Scene::getTerrainNormal(std::vector<unsigned char> & heightmap, size_t x, size_t y)
{
    float dx, dy;
    if (x == 0)
        dx = ((float)heightmap[y * 513 + (x + 1)] - (float)heightmap[y * 513 + x]) * heightMultiplier;
    else if (x == 512)
        dx = ((float)heightmap[y * 513 + x] - (float)heightmap[y * 513 + (x - 1)]) * heightMultiplier;
    else
        dx = ((float)heightmap[y * 513 + (x + 1)] - (float)heightmap[y * 513 + (x - 1)]) * 0.5f * heightMultiplier;

    if (y == 0)
        dy = ((float)heightmap[(y + 1) * 513 + x] - (float)heightmap[y * 513 + x]) * heightMultiplier;
    else if (y == 512)
        dy = ((float)heightmap[y * 513 + x] - (float)heightmap[(y - 1) * 513 + x]) * heightMultiplier;
    else
        dy = ((float)heightmap[(y + 1) * 513 + x] - (float)heightmap[(y - 1) * 513 + x]) * 0.5f * heightMultiplier;

    float sizefactor = 1.0f / sqrt(dx * dx + dy * dy + 1.0f);
    return Vector3(-dx * sizefactor, -dy * sizefactor, 1.0f * sizefactor);
}

void Scene::rebuildTerrainBuffers()
{
    std::vector<Vector3> positions(512 * 512 * 6);
    std::vector<Vector3> normals(512 * 512 * 6);

    for (size_t y = 0; y < 512; y++)
    {
        for (size_t x = 0; x < 512; x++)
        {
            size_t idx = (y * 512 + x) * 6;
            positions[idx + 0] = getTerrainVertex(globaal_heightmap, x, y);
            positions[idx + 1] = getTerrainVertex(globaal_heightmap, x + 1, y);
            positions[idx + 2] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
            positions[idx + 3] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
            positions[idx + 4] = getTerrainVertex(globaal_heightmap, x, y + 1);
            positions[idx + 5] = getTerrainVertex(globaal_heightmap, x, y);

            normals[idx + 0] = getTerrainNormal(globaal_heightmap, x, y);
            normals[idx + 1] = getTerrainNormal(globaal_heightmap, x + 1, y);
            normals[idx + 2] = getTerrainNormal(globaal_heightmap, x + 1, y + 1);
            normals[idx + 3] = getTerrainNormal(globaal_heightmap, x + 1, y + 1);
            normals[idx + 4] = getTerrainNormal(globaal_heightmap, x, y + 1);
            normals[idx + 5] = getTerrainNormal(globaal_heightmap, x, y);
        }
    }

    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);
}

bool Scene::loadTerrain()
{
    globaal_heightmap.resize(513 * 513);

    std::ifstream terrainfile("heightmap.raw", std::ios::binary);
    if (!terrainfile.is_open())
    {
        std::cout << "Failed to open heightmap.raw" << std::endl;
        return false;
    }
    terrainfile.read(reinterpret_cast<char *>(&globaal_heightmap[0]), 513 * 513);
    terrainfile.close();

    glGenBuffers(1, &vertexbufferobject_position);
    glGenBuffers(1, &vertexbufferobject_normal);
    rebuildTerrainBuffers();

    return true;
}

// MOVED TO MESH.CPP

//work in progress change later to a circle.
// void Scene::initSunMesh()
// {
//     float s = 18.0f;
//     // Vector3 c = sunPosition;

//     // 36 vertices forming a cube around sunPosition
//     Vector3 v[8] = {
//         Vector3(-s, -s, -s),
//         Vector3(s, -s, -s),
//         Vector3(s, s, -s),
//         Vector3(-s, s, -s),
//         Vector3(-s, -s, s),
//         Vector3(s, -s, s),
//         Vector3(s, s, s),
//         Vector3(-s, s, s),
//     };

//     int idx[36] = {
//         0,1,2, 2,3,0, // bottom
//         4,5,6, 6,7,4, // top
//         0,1,5, 5,4,0, // front
//         2,3,7, 7,6,2, // back
//         0,3,7, 7,4,0, // left
//         1,2,6, 6,5,1  // right
//     };

//     std::vector<Vector3> sunVerts(36);
//     for (int i = 0; i < 36; ++i)
//         sunVerts[i] = v[idx[i]];

//     glGenBuffers(1, &sunVBO);
//     glBindBuffer(GL_ARRAY_BUFFER, sunVBO);
//     glBufferData(GL_ARRAY_BUFFER, sunVerts.size() * 3 * sizeof(float), &sunVerts[0], GL_STATIC_DRAW);
// }