#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform vec3 model_offset;

in vec4 in_position;
in vec3 in_normal;

out vec3 _normal;
out vec4 _position;

void main()
{
    vec4 worldPos = in_position;
    worldPos.xyz += model_offset;

    _normal = in_normal;
    _position = worldPos;
    gl_Position = matprojection * (matmodelview * worldPos);
}