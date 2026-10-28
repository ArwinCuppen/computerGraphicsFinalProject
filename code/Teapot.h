#pragma once

#include "libs.h"
#include "geometry.h"

class Teapot
{
public:
	Teapot();
	~Teapot();

	bool loadGL();
	GLuint getProgram() const;

private:
	GLuint program;
	std::vector<Vector3> positions;
	std::vector<Vector3> normals;
};
