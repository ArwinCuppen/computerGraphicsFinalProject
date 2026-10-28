#include "libs.h"
#include "Workshop2.h"

// Initialize procedural geometry arrays
static const int TERRAIN_WIDTH = 512;
static const int TERRAIN_HEIGHT = 512;

Workshop2::Workshop2(InputState & inputstate) : inputstate(inputstate)
{
	width = 800;
	height = 600;
}

bool Workshop2::initialize()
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
	fpsCamera = FPSCamera(width, height);

	// Set initial viewpoint position (enhanced for FPS style)
	viewpoint = Vector3(-150.0f, 200.0f, -100.0f);  // Y locked to ground level
	viewtarget = Vector3(0.0f, 250.0f, 0.0f);

	// Generate some procedural trees along the terrain for demonstration
	generateProceduralTrees(10);  // Generate 10 procedural trees

	return true;
}

void Workshop2::generateProceduralTrees(int treeCount)
{
	for (int i = 0; i < treeCount; ++i) {
		float x = -200.0f + static_cast<float>(i) * 30.0f;  // Space trees along X axis
		float z = 150.0f + sin(static_cast<float>(i)) * 50.0f;  // Add some Z variation

		ProceduralTree::generate(
			proceduralPositions, proceduralNormals,
			x, z,                          // Position on XZ plane (Y will be set to ground level)
			0.3f + sin(static_cast<float>(i) * M_PI / treeCount) * 0.2f,  // Varying trunk radius
			4.0f + cos(static_cast<float>(i) * M_PI / treeCount) * 1.5f,  // Varying trunk height
			3,                             // Three foliage layers for pine-like trees
			2.5f                          // Foliage spread (cone shape)
		);
	}
}

void Workshop2::update(int width, int height, double deltatime)
{
	this->width = width;
	this->height = height;


 	bool w_is_pressed = inputstate.keysdown[SDLK_w];
	// bool rougher = inputstate.keysdown[SDLK_PLUS];
	// bool smoother = inputstate.keysdown[SDLK_MINUS];

	if (w_is_pressed && !w_was_pressed) {
		wireframeMode = !wireframeMode;
	}

    w_was_pressed = w_is_pressed;

	// Height multiplier adjustments for terrain visualization
	bool plusorminus = false;

	if (inputstate.keysdown[SDLK_PLUS] || inputstate.keysdown[SDLK_EQUALS]) {
		heightMultiplier += 5.0f * deltatime;
		plusorminus = true;
	}
	if (inputstate.keysdown[SDLK_MINUS] || inputstate.keysdown[SDLK_UNDERSCORE]) {
		heightMultiplier -= 5.0f * deltatime;
		plusorminus = true;
	}

	if (plusorminus) {
		std::vector<Vector3> positions(512 * 512 *6);
		for (size_t y = 0; y < 512; y++) {
			for (size_t x =0; x < 512; x++) {
				//copied from function loadTerrain
				positions[(y * 512 + x) * 6 + 0] = getTerrainVertex(globaal_heightmap, x, y);
				positions[(y * 512 + x) * 6 + 1] = getTerrainVertex(globaal_heightmap, x + 1, y);
				positions[(y * 512 + x) * 6 + 2] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
				positions[(y * 512 + x) * 6 + 3] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
				positions[(y * 512 + x) * 6 + 4] = getTerrainVertex(globaal_heightmap, x, y + 1);
				positions[(y * 512 + x) * 6 + 5] = getTerrainVertex(globaal_heightmap, x, y);

			}
		}
		glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
		glBufferData(GL_ARRAY_BUFFER, 512*512*6*3* sizeof(float), &positions[0], GL_STATIC_DRAW);
	}

	// FPS Camera Movement Control (enhanced with WASD-like keys)
	// h = left, l = right, k = forward, j = backward

	float moveDistance = 30.0f * static_cast<float>(deltatime);  // Movement speed in meters per second

	if (inputstate.keysdown[SDLK_h]) {
		viewpoint.x() -= 15.0f;  // Strafe left along world X axis
	}
	if (inputstate.keysdown[SDLK_l]) {
		viewpoint.x() += 15.0f;  // Strafe right along world X axis
	}
	if (inputstate.keysdown[SDLK_k]) {
		viewpoint.z() += moveDistance;  // Move forward in world Z direction
	}
	if (inputstate.keysdown[SDLK_j]) {
		viewpoint.z() -= moveDistance;  // Move backward
	}

	// Y-Axis Collision: Lock camera to ground level (Y = 200.0f)
	viewpoint.y() = 200.0f;

	// Calculate view target to look slightly ahead in direction of movement
	viewtarget = Vector3(
		viewpoint.x() + cos(viewpoint.z() * 0.05f),
		viewpoint.y(),
		viewpoint.z() + sin(viewpoint.z() * 0.05f)
	);

	// Generate and render water mesh (animated river plane)
	generateWaterMesh();

	// Toggle procedural tree generation on R key press
	if (inputstate.keyspress[SDLK_r] && !inputstate.keyspress[SDLK_R]) {
		generateProceduralTrees(5);  // Add 5 new trees along the river channel
	}

	// Clean up procedural geometry arrays for next frame if needed
	proceduralPositions.clear();
	proceduralNormals.clear();
}

void Workshop2::render()
{
	//set the size of the rendering area
	glViewport(0, 0, width, height);


	//modelview transform matrix
	Matrix4 modelviewmatrix = Matrix4::lookAtMatrix(viewpoint,
						                                                viewtarget,
						                                                Vector3(0.0f, 1.0f, 1.0f));
	//projection transform matrix
	Matrix4 projectionmatrix = Matrix4::perspectiveMatrix((float)M_PI_4, (float)width / height, 1.0f, 10000.0f);


	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//use the terrain shader
	glUseProgram(terrainshader.getProgram());
	//set our matrices as "uniform" variables
	glUniformMatrix4fv(glGetUniformLocation(terrainshader.getProgram(), "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
	glUniformMatrix4fv(glGetUniformLocation(terrainshader.getProgram(), "matprojection"), 1, GL_TRUE, projectionmatrix.elements());


	glUniform3f(glGetUniformLocation(terrainshader.getProgram(), "camera_position"), viewpoint.x(), viewpoint.y(), viewpoint.z());

	//set vertex position data
	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);


	//set vertex normal data
	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);

	if (wireframeMode) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	//draw the terrain
	glDrawArrays(GL_TRIANGLES, 0, 512 * 512 * 6);


	if (!proceduralPositions.empty()) {
		// Render procedural trees using vertex buffer
		glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
		glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, 0);

		glDrawArrays(GL_TRIANGLES, 0, proceduralPositions.size());

		disableVertexAttribArray();
	}

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);
}


Vector3 Workshop2::getTerrainVertex(std::vector<unsigned char> & heightmap, size_t x, size_t y)
{
    float height = heightmap[y * 513 + x] * heightMultiplier; //the multiplier for +-
	//return the position of a point on the heightmap
	//The y axis is reversed here
	return Vector3(x - 256.0f, 256.0f -y, height);
}
Vector3 Workshop2::getTerrainNormal(std::vector<unsigned char> & heightmap, size_t x, size_t y)
{
	//get the height difference along the X and Y directions
	float dx, dy;
	if (x == 0)
		dx = (float)heightmap[y * 513 + (x + 1)] * 0.5f - (float)heightmap[y * 513 + x] * 0.5f;
	else if (x == 512)
		dx = (float)heightmap[y * 513 + x] * 0.5f - (float)heightmap[y * 513 + (x - 1)] * 0.5f;
	else
		dx = (float)heightmap[y * 513 + (x + 1)] * 0.5f - (float)heightmap[y * 513 + (x - 1)] * 0.5f;
	if (y == 0)
		dy = (float)heightmap[(y + 1) * 513 + x] * 0.5f - (float)heightmap[y * 513 + x] * 0.5f;
	else if (y == 512)
		dy = (float)heightmap[y * 513 + x] * 0.5f - (float)heightmap[(y - 1) * 513 + x] * 0.5f;
	else
		dy = (float)heightmap[(y + 1) * 513 + x] * 0.5f - (float)heightmap[(y - 1) * 513 + x] * 0.5f;

	//use this to compute a normal vector:
	//u = (1, 0, dx); v = (0, 1, dy)
	//n = || (u x v) ||  ->  normalize(u cross v)
	//becomes: n = || (-dx, -dy, 1) ||
	float sizefactor = 1.0f / sqrt(dx * dx + dy * dy + 1.0f);
	return Vector3(-dx * sizefactor, -dy * sizefactor, 1.0f * sizefactor);
}

bool Workshop2::loadTerrain()
{
	//this array contains the heights at the terrain points
	globaal_heightmap.resize(513 * 513);

	//read heightmap image file into array "heightmap"
	std::ifstream terrainfile("heightmap.raw", std::ios::binary);
	terrainfile.read(reinterpret_cast<char *>(&globaal_heightmap[0]), 513 * 513);
	terrainfile.close();


	//large arrays of position and normal vectors
	//containing 512 x 512 tiles
	//each tile consists of 2 triangles (3 * 2 = 6 vectors)
	std::vector<Vector3> positions(512 * 512 * 6);
	std::vector<Vector3> normals(512 * 512 * 6);


	size_t x;
	size_t y;
	for (y = 0; y < 512; y++) {
		for (x = 0; x < 512; x++) {
			positions[(y * 512 + x) * 6 + 0] = getTerrainVertex(globaal_heightmap, x, y);
			positions[(y * 512 + x) * 6 + 1] = getTerrainVertex(globaal_heightmap, x + 1, y);
			positions[(y * 512 + x) * 6 + 2] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
			positions[(y * 512 + x) * 6 + 3] = getTerrainVertex(globaal_heightmap, x + 1, y + 1);
			positions[(y * 512 + x) * 6 + 4] = getTerrainVertex(globaal_heightmap, x, y + 1);
			positions[(y * 512 + x) * 6 + 5] = getTerrainVertex(globaal_heightmap, x, y);

			normals[(y * 512 + x) * 6 + 0] = getTerrainNormal(globaal_heightmap, x, y);
			normals[(y * 512 + x) * 6 + 1] = getTerrainNormal(globaal_heightmap, x + 1, y);
			normals[(y * 512 + x) * 6 + 2] = getTerrainNormal(globaal_heightmap, x + 1, y + 1);
			normals[(y * 512 + x) * 6 + 3] = getTerrainNormal(globaal_heightmap, x + 1, y + 1);
			normals[(y * 512 + x) * 6 + 4] = getTerrainNormal(globaal_heightmap, x, y + 1);
			normals[(y * 512 + x) * 6 + 5] = getTerrainNormal(globaal_heightmap, x, y);
		}
	}



	//Use the arrays "positions" and "normals" to fill two vertex buffer objects
	//These are essentially arrays of data to be stored in the GPU memory
	//First create a new vertex buffer object
	glGenBuffers(1, &vertexbufferobject_position);
	//then bind it, so that the next operation is performed on this object
	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_position);
	//send the data to the GPU
	//arguments after GL_ARRAY_BUFFER: size of data in bytes, pointer to start of data, expected method of updating the data
	glBufferData(GL_ARRAY_BUFFER, 512 * 512 * 6 * 3 * sizeof(float), &positions[0], GL_STATIC_DRAW);


	//repeat of the above, now for the normal array
	glGenBuffers(1, &vertexbufferobject_normal);
	glBindBuffer(GL_ARRAY_BUFFER, vertexbufferobject_normal);
	glBufferData(GL_ARRAY_BUFFER, 512 * 512 * 6 * 3 * sizeof(float), &normals[0], GL_STATIC_DRAW);

	return true;
}

void Workshop2::disableVertexAttribArray() const {
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

// ============================================================================
// Procedural Tree Generation Implementation
// ============================================================================

void ProceduralTree::generate(
    std::vector<Vector3>& positions,
    std::vector<Vector3>& normals,
    float x,
    float z,
    float trunkRadius,
    float trunkHeight,
    int foliageLayers,
    float foliageSpread
) {
    // Trunk (cylinder with quad approximation)
    int segmentCount = 4;  // Low-poly cylinder

    Vector3 centerPos(x, 10.0f, z);  // Base on ground level

    // Generate trunk vertices (4 sides x 2 height levels + base)
    for (int side = 0; side < segmentCount; ++side) {
        float angle = (static_cast<float>(side) / static_cast<float>(segmentCount)) * 2.0f * M_PI;
        float radiusAtBase = trunkRadius;

        // Base vertex
        positions.push_back(Vector3(
            centerPos.x() + cos(angle) * radiusAtBase,
            5.0f,
            centerPos.z() + sin(angle) * radiusAtBase
        ));
        normals.push_back(Vector3(cos(angle), 0.0f, sin(angle)));

        // Top vertex (at foliage start height)
        positions.push_back(Vector3(
            centerPos.x() + cos(angle) * radiusAtBase,
            trunkHeight + 5.0f,
            centerPos.z() + sin(angle) * radiusAtBase
        ));
        normals.push_back(Vector3(cos(angle), 0.0f, sin(angle)));
    }

    // Cone foliage layers (pine-like trees)
    float baseFoliageRadius = foliageSpread;
    for (int layer = 0; layer < foliageLayers; ++layer) {
        float currentRadius = baseFoliageRadius * (1.0f - static_cast<float>(layer) / foliageLayers);
        float heightOffset = 5.0f + static_cast<float>(layer) * 2.0f;  // Above trunk

        for (int segment = 0; segment < segmentCount; ++segment) {
            float angle = (static_cast<float>(segment) / static_cast<float>(segmentCount)) * 2.0f * M_PI;

            // Outer vertex
            positions.push_back(Vector3(
                x + cos(angle) * currentRadius,
                heightOffset,
                z + sin(angle) * currentRadius
            ));
            normals.push_back(Vector3(cos(angle), 0.0f, sin(angle)));

            // Inner vertex (towards center)
            positions.push_back(Vector3(
                x + cos(angle) * currentRadius * 0.7f,
                heightOffset + 1.0f,
                z + sin(angle) * currentRadius * 0.7f
            ));
            normals.push_back(Vector3(cos(angle), 0.0f, sin(angle)));
        }
    }
}

// ============================================================================
// Water Mesh Generation Functions (Procedural River)
// ============================================================================

void Workshop2::generateWaterMesh()
{
	if (waterVertexCount > 0) {
		return;  // Already generated
	}

	// Create a semi-transparent plane representing the river
	int resolution = 64;
	waterVertexCount = 2 * resolution * resolution;

	std::vector<Vector3> waterPositions(waterVertexCount);
	std::vector<Vector3> waterNormals(waterVertexCount);
	std::vector<Vector2> waterUVs(waterVertexCount);

	for (int y = 0; y < resolution; ++y) {
		for (int x = 0; x < resolution; ++x) {
			float u = static_cast<float>(x) / static_cast<float>(resolution - 1);
			float v = 1.0f - static_cast<float>(y) / static_cast<float>(resolution - 1);

			// River channel along diagonal of terrain
			Vector3 waterVertex(
				-200.0f + u * 400.0f,
				50.0f,  // Lower than terrain (water is below ground)
				-100.0f + v * 300.0f
			);

			waterPositions[(y * resolution + x) * 2] = waterVertex;
			waterNormals[(y * resolution + x) * 2] = Vector3(0.0f, -1.0f, 0.0f);  // Upward normal for rendering below ground

			waterUVs[(y * resolution + x)] = Vector2(u, v);
		}
	}

	glBindBuffer(GL_ARRAY_BUFFER, waterVBO);
	glBindVertexArray(waterVAO);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, &waterPositions[0].e[0]);
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, &waterNormals[0].e[0]);
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 0, &waterUVs[0].x);
	glEnableVertexAttribArray(3);
}
