#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform mat4 matworld;
uniform mat4 matsightmatrix;  // Shadow camera view matrix (lookat origin)

in vec4 in_position;

// End of header part

// Variables from vertex to fragment shader
out vec4 _position;
out float _visibility;

void main() {
    // Transform the vertex position to screen coordinates
    gl_Position = matprojection * matsightmatrix * (matworld * in_position);

    // Pass visibility information for shadow determination
    _position = matmodelview * in_position;
}
