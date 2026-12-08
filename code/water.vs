#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform float time;

in vec4 in_position;

out vec4 _position;

void main()
{
    vec4 worldPos = in_position;

    // Gentle 3D surface swell flowing downstream (+X)
    float wave1 = sin(worldPos.x * 0.18 - time * 2.1 + worldPos.y * 0.11) * 0.07;
    float wave2 = cos(worldPos.x * 0.31 - time * 1.6 - worldPos.y * 0.23) * 0.04;
    worldPos.z += wave1 + wave2;

    _position = worldPos;
    gl_Position = matprojection * (matmodelview * worldPos);
}