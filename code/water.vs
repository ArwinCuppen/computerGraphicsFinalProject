#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform mat4 matworld;

in vec4 in_position;
in vec2 in_uv;

// End of header part

// Variables from vertex to fragment shader
out vec3 _position;
out vec2 _uv;

void main() {
    // Transform the vertex position to screen coordinates
    gl_Position = matprojection * (matmodelview * in_position);

    // Pass position and UV to fragment shader for wave effects
    _position = in_position.xyz();
    _uv = in_uv;
}
