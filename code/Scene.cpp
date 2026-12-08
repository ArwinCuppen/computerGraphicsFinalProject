#include "libs.h"
#include "Scene.h"


// Initialize procedural geometry arrays
// static const int TERRAIN_WIDTH = 512;
// static const int TERRAIN_HEIGHT = 512;

Scene::Scene(InputState & inputstate) 
: inputstate(inputstate),
	width(800),
	height(600),
	cameraYaw(0.0f),
	cameraPitch(-0.08f),
	eyeHeight(6.0f),
	vertexbufferobject_position(0),
	vertexbufferobject_normal(0),
	waterVBO(0),
    waterVertexCount(0),
    sunAngle(0.35f),
    elapsedTime(0.0f),
	wireframeMode(false)
{}

bool Scene::initialize()
{
	//attempt to load our terrain data
	generateRollingHills();
    generateRiver();

    if (!terrainshader.loadShaderProgram("terrain"))
    {
        std::cout << terrainshader.getErrorMessage() << std::endl;
        return false;
    }
    if (!watershader.loadShaderProgram("water"))
    {
        std::cout << watershader.getErrorMessage() << std::endl;
        return false;
    }

	//enable depth testing and set to "Less or Equal" mode
	//only pixels that are closer or equally close are shown
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

	// Initialize FPS Camera system with enhanced approach
	// fpsCamera = FPSCamera(width, height);

	// spawnpoint
    float startX = -120.0f;
    float startY = -80.0f;
    viewpoint = Vector3(startX, startY, getTerrainHeightAt(startX, startY) + eyeHeight);
    cameraYaw = 0.35f;
    cameraPitch = -0.10f;

	Vector3 forward(
		cos(cameraPitch) * cos(cameraYaw),
		cos(cameraPitch) * sin(cameraYaw),
		sin(cameraPitch)
	);
	viewtarget = viewpoint + forward;

	sunPosition = Vector3(250.0f, 80.0f, 180.0f);
	sunIntensity = Vector3(1.0f, 0.98f, 0.92f);
	// initSunMesh();
    // round sphere sun (20 stacks x 24 slices)
    sunMesh = Mesh::createSphere(28.0f, 24, 32, Vector3(1.0f, 0.96f, 0.72f));
    sunMesh.setUnlit(true);

    //forest
    generateForest();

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
    elapsedTime += dt;

    if (inputstate.keyspress[SDLK_p])
        wireframeMode = !wireframeMode;

    // --- 1. FPS Camera Look (Mouse + Q/E keys) ---
    float mouseSensitivity = 0.0025f;
    cameraYaw += inputstate.mouseDX * mouseSensitivity;
    cameraPitch += inputstate.mouseDY * mouseSensitivity;

    float keyTurnSpeed = 1.8f * dt;
    if (inputstate.keysdown[SDLK_q]) cameraYaw += keyTurnSpeed;
    if (inputstate.keysdown[SDLK_e]) cameraYaw -= keyTurnSpeed;

    const float maxPitch = 1.48f;
    cameraPitch = std::clamp(cameraPitch, -maxPitch, maxPitch);

    // --- 2. FPS Movement (Arrow Keys + WASD) ---
    Vector3 flatForward(cos(cameraYaw), sin(cameraYaw), 0.0f);
    Vector3 right(sin(cameraYaw), -cos(cameraYaw), 0.0f);

    float moveSpeed = 65.0f * dt;

    if (inputstate.keysdown[SDLK_UP] || inputstate.keysdown[SDLK_w])
        viewpoint += flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_DOWN] || inputstate.keysdown[SDLK_s])
        viewpoint -= flatForward * moveSpeed;
    if (inputstate.keysdown[SDLK_RIGHT] || inputstate.keysdown[SDLK_d])
        viewpoint += right * moveSpeed;
    if (inputstate.keysdown[SDLK_LEFT] || inputstate.keysdown[SDLK_a])
        viewpoint -= right * moveSpeed;

    if (inputstate.keysdown[SDLK_SPACE])
        viewpoint.z() += moveSpeed;
    if (inputstate.keysdown[SDLK_LSHIFT])
        viewpoint.z() -= moveSpeed;

        //borders to movement
    // viewpoint.x() = std::clamp(viewpoint.x(), -250.0f, 250.0f);
    // viewpoint.y() = std::clamp(viewpoint.y(), -250.0f, 250.0f);

    // floor & water surface collision
    float groundZ = computeProceduralHeight(viewpoint.x(), viewpoint.y());
    float walkSurfaceZ = std::max(groundZ, WATER_LEVEL - 1.2f);
    float floorZ = walkSurfaceZ + eyeHeight;
    if (viewpoint.z() < floorZ)
        viewpoint.z() = floorZ;

    Vector3 lookDir(
        cos(cameraPitch) * cos(cameraYaw),
        cos(cameraPitch) * sin(cameraYaw),
        sin(cameraPitch)
    );
    viewtarget = viewpoint + lookDir;

    // --- 4. Slow Round Sun Orbit ---
    float orbitSpeed = 0.04f; // Slow, realistic sun movement
    sunAngle += orbitSpeed * dt;

    float orbitRadius = 460.0f;
    sunPosition.x() = orbitRadius * cos(sunAngle);
    sunPosition.y() = 90.0f;
    sunPosition.z() = orbitRadius * sin(sunAngle);

    float sunHeight = sin(sunAngle);
    float dayFactor = std::clamp(sunHeight, 0.0f, 1.0f);
    float sunsetGlow = std::clamp(1.0f - std::abs(sunHeight) * 3.0f, 0.0f, 1.0f) * (sunHeight > -0.15f ? 1.0f : 0.0f);

    sunIntensity = Vector3(
        0.16f + 0.84f * dayFactor + 0.15f * sunsetGlow,
        0.18f + 0.78f * dayFactor,
        0.26f + 0.66f * dayFactor - 0.10f * sunsetGlow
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

    //static cast ebcause sin is not float
    float dayFactor = std::clamp(static_cast<float>(sin(sunAngle)), 0.0f, 1.0f);
    Vector3 skyColor(
        0.06f + 0.49f * dayFactor,
        0.08f + 0.72f * dayFactor,
        0.16f + 0.76f * dayFactor
    );

    glClearColor(skyColor.x(), skyColor.y(), skyColor.z(), 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GLuint prog = terrainshader.getProgram();
    glUseProgram(prog);

    glUniformMatrix4fv(glGetUniformLocation(prog, "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
    glUniformMatrix4fv(glGetUniformLocation(prog, "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
    glUniform3f(glGetUniformLocation(prog, "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());
    glUniform3f(glGetUniformLocation(prog, "light_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());
    glUniform3f(glGetUniformLocation(prog, "light_intensity"), sunIntensity.x(), sunIntensity.y(), sunIntensity.z());
    glUniform3f(glGetUniformLocation(prog, "sky_color"), skyColor.x(), skyColor.y(), skyColor.z());

    if (wireframeMode)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // 1. Draw Rolling Hills Terrain (1 draw call)
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 1);
    glUniform1i(glGetUniformLocation(prog, "is_unlit"), 0);
    glUniform1i(glGetUniformLocation(prog, "use_vertex_color"), 0);
    glUniform3f(glGetUniformLocation(prog, "model_offset"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(prog, "object_color"), 1.0f, 1.0f, 1.0f);

    GLint posLoc  = glGetAttribLocation(prog, "in_position");
    GLint normLoc = glGetAttribLocation(prog, "in_normal");
    GLint colLoc  = glGetAttribLocation(prog, "in_color");

    if (colLoc >= 0)
        glDisableVertexAttribArray(colLoc);

    if (posLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
        glEnableVertexAttribArray(posLoc);
        glVertexAttribPointer(posLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    if (normLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
        glEnableVertexAttribArray(normLoc);
        glVertexAttribPointer(normLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }
    glDrawArrays(GL_TRIANGLES, 0, GRID_SIZE * GRID_SIZE * 6);

    if (posLoc >= 0)  glDisableVertexAttribArray(posLoc);
    if (normLoc >= 0) glDisableVertexAttribArray(normLoc);
    //draw forest
    glUniform1i(glGetUniformLocation(prog, "is_terrain"), 0);
    forestMesh.setPosition(Vector3(0.0f, 0.0f, 0.0f));
    forestMesh.draw(prog);

    //round sun
    sunMesh.setPosition(sunPosition);
    sunMesh.draw(prog);

    // WATER PART
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GLuint waterProg = watershader.getProgram();
    glUseProgram(waterProg);

    glUniformMatrix4fv(glGetUniformLocation(waterProg, "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
    glUniformMatrix4fv(glGetUniformLocation(waterProg, "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
    glUniform3f(glGetUniformLocation(waterProg, "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());
    glUniform3f(glGetUniformLocation(waterProg, "light_position"), sunPosition.x(), sunPosition.y(), sunPosition.z());
    glUniform3f(glGetUniformLocation(waterProg, "light_intensity"), sunIntensity.x(), sunIntensity.y(), sunIntensity.z());
    glUniform3f(glGetUniformLocation(waterProg, "sky_color"), skyColor.x(), skyColor.y(), skyColor.z());
    glUniform1f(glGetUniformLocation(waterProg, "time"), elapsedTime);

    GLint waterPosLoc = glGetAttribLocation(waterProg, "in_position");
    if (waterPosLoc >= 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
        glEnableVertexAttribArray(waterPosLoc);
        glVertexAttribPointer(waterPosLoc, 3, GL_FLOAT, GL_FALSE, 0, 0);
    }

    glDrawArrays(GL_TRIANGLES, 0, waterVertexCount);

    if (waterPosLoc >= 0)
        glDisableVertexAttribArray(waterPosLoc);

    glDisable(GL_BLEND);
}

float Scene::getRiverCenterY(float worldX) const
{
    // Winding river path across the map
    return 52.0f * sin(worldX * 0.014f) + 18.0f * cos(worldX * 0.029f);
}

float Scene::computeProceduralHeight(float worldX, float worldY) const
{
    // Multi-octave rolling hills (smooth, rounded contours, no sharp spikes)
    float h1 = 18.0f * sin(worldX * 0.015f) * cos(worldY * 0.015f);
    float h2 =  9.5f * sin(worldX * 0.031f + 1.1f) + 8.5f * cos(worldY * 0.027f - 0.6f);
    float h3 =  3.0f * sin((worldX + worldY) * 0.055f);
    float hillHeight = 22.0f + h1 + h2 + h3;

    // Carve smooth river valley along getRiverCenterY(worldX)
    float distToRiver = std::abs(worldY - getRiverCenterY(worldX));
    float innerHalfWidth = 14.0f;
    float bankOuterWidth = 52.0f;

    float t = std::clamp((distToRiver - innerHalfWidth) / (bankOuterWidth - innerHalfWidth), 0.0f, 1.0f);
    float smoothBank = t * t * (3.0f - 2.0f * t); // Hermite smoothstep

    float riverbedDepth = -4.2f;
    return riverbedDepth * (1.0f - smoothBank) + hillHeight * smoothBank;
}

void Scene::generateRollingHills()
{
    const size_t stride = GRID_SIZE + 1;
    heightfield.resize(stride * stride);

    for (size_t y = 0; y < stride; ++y)
    {
        float worldY = 256.0f - static_cast<float>(y) * TILE_SIZE;
        for (size_t x = 0; x < stride; ++x)
        {
            float worldX = -256.0f + static_cast<float>(x) * TILE_SIZE;
            heightfield[y * stride + x] = computeProceduralHeight(worldX, worldY);
        }
    }

    std::vector<Vector3> positions(GRID_SIZE * GRID_SIZE * 6);
    std::vector<Vector3> normals(GRID_SIZE * GRID_SIZE * 6);

    for (size_t y = 0; y < GRID_SIZE; ++y)
    {
        for (size_t x = 0; x < GRID_SIZE; ++x)
        {
            size_t idx = (y * GRID_SIZE + x) * 6;
            positions[idx + 0] = getTerrainVertex(x, y);
            positions[idx + 1] = getTerrainVertex(x + 1, y);
            positions[idx + 2] = getTerrainVertex(x + 1, y + 1);
            positions[idx + 3] = getTerrainVertex(x + 1, y + 1);
            positions[idx + 4] = getTerrainVertex(x, y + 1);
            positions[idx + 5] = getTerrainVertex(x, y);

            normals[idx + 0] = getTerrainNormal(x, y);
            normals[idx + 1] = getTerrainNormal(x + 1, y);
            normals[idx + 2] = getTerrainNormal(x + 1, y + 1);
            normals[idx + 3] = getTerrainNormal(x + 1, y + 1);
            normals[idx + 4] = getTerrainNormal(x, y + 1);
            normals[idx + 5] = getTerrainNormal(x, y);
        }
    }

    glGenBuffers(1, &vertexbufferobject_position);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);

    glGenBuffers(1, &vertexbufferobject_normal);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);
}

void Scene::generateRiver()
{
    const int lengthSegments = 256;
    const int widthSegments  = 20;
    const float riverHalfSpan = 36.0f; // Tucks cleanly into the sandy banks at z = 0.25

    std::vector<Vector3> waterVerts;
    waterVerts.reserve(lengthSegments * widthSegments * 6);

    for (int i = 0; i < lengthSegments; ++i)
    {
        float x0 = -256.0f + (512.0f * static_cast<float>(i)) / lengthSegments;
        float x1 = -256.0f + (512.0f * static_cast<float>(i + 1)) / lengthSegments;

        float cy0 = getRiverCenterY(x0);
        float cy1 = getRiverCenterY(x1);

        for (int j = 0; j < widthSegments; ++j)
        {
            float v0 = -1.0f + 2.0f * static_cast<float>(j) / widthSegments;
            float v1 = -1.0f + 2.0f * static_cast<float>(j + 1) / widthSegments;

            Vector3 p00(x0, cy0 + v0 * riverHalfSpan, WATER_LEVEL);
            Vector3 p10(x1, cy1 + v0 * riverHalfSpan, WATER_LEVEL);
            Vector3 p11(x1, cy1 + v1 * riverHalfSpan, WATER_LEVEL);
            Vector3 p01(x0, cy0 + v1 * riverHalfSpan, WATER_LEVEL);

            waterVerts.push_back(p00);
            waterVerts.push_back(p10);
            waterVerts.push_back(p11);

            waterVerts.push_back(p11);
            waterVerts.push_back(p01);
            waterVerts.push_back(p00);
        }
    }

    waterVertexCount = static_cast<GLsizei>(waterVerts.size());

    glGenBuffers(1, &waterVBO);
    glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
    glBufferData(GL_ARRAY_BUFFER, waterVerts.size() * 3 * sizeof(float), &waterVerts[0], GL_STATIC_DRAW);
}

void Scene::generateForest()
{
    std::vector<Vector3> treePositions;
    std::vector<Vector3> treeNormals;
    std::vector<Vector3> treeColors;

    // Scatter trees across the hills using deterministic jitter, keeping clear of the river
    for (int gx = -220; gx <= 220; gx += 34)
    {
        for (int gy = -220; gy <= 220; gy += 34)
        {
            float seed = static_cast<float>(gx * 31 + gy * 17);
            float worldX = static_cast<float>(gx) + 12.0f * sin(seed * 0.13f);
            float worldY = static_cast<float>(gy) + 12.0f * cos(seed * 0.19f);

            // Skip river channel and sandy banks
            float groundZ = getTerrainHeightAt(worldX, worldY);
            if (groundZ < 3.5f)
                continue;

            float scale = 0.85f + 0.45f * (0.5f + 0.5f * sin(seed * 0.27f));
            Mesh::appendTree(
                treePositions,
                treeNormals,
                treeColors,
                Vector3(worldX, worldY, groundZ),
                scale,
                seed
            );
        }
    }

    forestMesh.setColor(Vector3(1.0f, 1.0f, 1.0f));
    forestMesh.upload(treePositions, treeNormals, treeColors);
}

Vector3 Scene::getTerrainVertex(size_t x, size_t y) const
{
    const size_t stride = GRID_SIZE + 1;
    float worldX = -256.0f + static_cast<float>(x) * TILE_SIZE;
    float worldY = 256.0f - static_cast<float>(y) * TILE_SIZE;
    return Vector3(worldX, worldY, heightfield[y * stride + x]);
}

Vector3 Scene::getTerrainNormal(size_t x, size_t y) const
{
    const size_t stride = GRID_SIZE + 1;
    float dx, dy;

    if (x == 0)
        dx = (heightfield[y * stride + (x + 1)] - heightfield[y * stride + x]) / TILE_SIZE;
    else if (x == GRID_SIZE)
        dx = (heightfield[y * stride + x] - heightfield[y * stride + (x - 1)]) / TILE_SIZE;
    else
        dx = (heightfield[y * stride + (x + 1)] - heightfield[y * stride + (x - 1)]) / (2.0f * TILE_SIZE);

    if (y == 0)
        dy = (heightfield[(y + 1) * stride + x] - heightfield[y * stride + x]) / TILE_SIZE;
    else if (y == GRID_SIZE)
        dy = (heightfield[y * stride + x] - heightfield[(y - 1) * stride + x]) / TILE_SIZE;
    else
        dy = (heightfield[(y + 1) * stride + x] - heightfield[(y - 1) * stride + x]) / (2.0f * TILE_SIZE);

    // Note: worldY decreases as grid y increases, so dZ/dWorldY = -dy
    float invLen = 1.0f / sqrt(dx * dx + dy * dy + 1.0f);
    return Vector3(-dx * invLen, dy * invLen, 1.0f * invLen);
}

float Scene::getTerrainHeightAt(float worldX, float worldY) const
{
    if (heightfield.empty())
        return 0.0f;

    const size_t stride = GRID_SIZE + 1;
    float gx = std::clamp((worldX + 256.0f) / TILE_SIZE, 0.0f, static_cast<float>(GRID_SIZE));
    float gy = std::clamp((256.0f - worldY) / TILE_SIZE, 0.0f, static_cast<float>(GRID_SIZE));

    size_t x0 = static_cast<size_t>(gx);
    size_t y0 = static_cast<size_t>(gy);
    size_t x1 = std::min(x0 + 1, static_cast<size_t>(GRID_SIZE));
    size_t y1 = std::min(y0 + 1, static_cast<size_t>(GRID_SIZE));

    float tx = gx - static_cast<float>(x0);
    float ty = gy - static_cast<float>(y0);

    float h00 = heightfield[y0 * stride + x0];
    float h10 = heightfield[y0 * stride + x1];
    float h01 = heightfield[y1 * stride + x0];
    float h11 = heightfield[y1 * stride + x1];

    float h0 = h00 * (1.0f - tx) + h10 * tx;
    float h1 = h01 * (1.0f - tx) + h11 * tx;
    return h0 * (1.0f - ty) + h1 * ty;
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