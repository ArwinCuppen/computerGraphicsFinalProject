#include "libs.h"
#include "Workshop2.h"

Workshop2::Workshop2(InputState & inputstate) : inputstate(inputstate)
{}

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

	viewpoint = Vector3(-150.0f, -400.0f, 300.0f);
	viewtarget = Vector3(0.0f, 0.0f, 50.0f);

    float dx = viewtarget.x() - viewpoint.x();
    float dy = viewtarget.y() - viewpoint.y();
    float dz = viewtarget.z() - viewpoint.z();

    cameraLeftRight = atan2(dy, dx);
    float dist_xy = sqrt(dx * dx + dy * dy);
    cameraUpDown = atan2(dz, dist_xy);


	return true;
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

	//keystrokes for looking around = arrow keys
	if (inputstate.keysdown[SDLK_LEFT]) {
		cameraLeftRight += 2.0f * deltatime;
	}
	if (inputstate.keysdown[SDLK_RIGHT]) {
		cameraLeftRight -= 2.0f * deltatime;
	}
	if (inputstate.keysdown[SDLK_UP]) {
		cameraUpDown += 2.0f * deltatime;
	}
	if (inputstate.keysdown[SDLK_DOWN]) {
		cameraUpDown -= 2.0f * deltatime;
	}

	if (cameraUpDown > 1.5f) {
		cameraUpDown = 1.5f;
	}
	if (cameraUpDown < -1.5f) {
		cameraUpDown = -1.5f;
	}

	//calculate direction to apply movement in that direction
	Vector3 forward (
		cos(cameraUpDown ) * cos(cameraLeftRight), //
		cos(cameraUpDown) * sin(cameraLeftRight),
		sin(cameraUpDown)
	);

	Vector3 straight(
		sin(cameraLeftRight),
		-cos(cameraLeftRight),
		0.0f
	);

	// //flip x and y as in lecture.
	// Vector3 sideways(
	// 	straight.y(),
	// 	straight.x(),
	// 	0.0f
	// );


	//apply movement speed in calculated direction
	//directional keys are hjkl nvim keys ;)
	float movementspeed = 200.0f * deltatime;

	float vx = viewpoint.x();
	float vy = viewpoint.y();
	float vz = viewpoint.z();


	if (inputstate.keysdown[SDLK_h]) {
		vx -= straight.x() * movementspeed;
		vy -= straight.y() * movementspeed;
	}
	if (inputstate.keysdown[SDLK_l]) {
		vx += straight.x() * movementspeed;
		vy += straight.y() *movementspeed;
	}
	if (inputstate.keysdown[SDLK_k]) {
		vx += forward.x() * movementspeed;
		vy += forward.y() *movementspeed;
        vz += forward.z() *movementspeed;
    }
	if (inputstate.keysdown[SDLK_j]) {
		vx -= forward.x() * movementspeed;
		vy -= forward.y() *movementspeed;
        vz -= forward.z() *movementspeed;
	}

	viewpoint = Vector3(vx, vy, vz);

	viewtarget = Vector3(
		viewpoint.x() + forward.x(),
		viewpoint.y() + forward.y(),
		viewpoint.z() + forward.z()
	);


	//movement tried to copy from last workshop

	// float turn


	// if (rougher) {
	// 	//multiply height
	// }
	// if (smoother) {
	// 	//mult height
	// }

	// TODO:
	//Update the viewpoint / viewtarget here
	//You can query keystates using eg. the boolean inputstate.keysdown[SDLK_LEFT]
	//Feel free to add variables to class Workshop2 to contain more data on the viewpoint's position and orientation

	//first person mode



}

void Workshop2::render()
{
	//set the size of the rendering area
	glViewport(0, 0, width, height);
	
	
	//modelview transform matrix
	Matrix4 modelviewmatrix = Matrix4::lookAtMatrix(viewpoint,
	                                                viewtarget,
	                                                Vector3(0.0f, 0.0f, 1.0f));
	//projection transform matrix
	Matrix4 projectionmatrix = Matrix4::perspectiveMatrix((float)M_PI_4, (float)width / height, 1.0f, 10000.0f);


	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//use the terrain shader
	glUseProgram(terrainshader.getProgram());
	//set our matrices as "uniform" variables
	glUniformMatrix4fv(glGetUniformLocation(terrainshader.getProgram(), "matmodelview"), 1, GL_TRUE, modelviewmatrix.elements());
	glUniformMatrix4fv(glGetUniformLocation(terrainshader.getProgram(), "matprojection"), 1, GL_TRUE, projectionmatrix.elements());
	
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

	//draw the data
	glDrawArrays(GL_TRIANGLES, 0, 512 * 512 * 6);
	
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
