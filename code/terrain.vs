#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform vec3 model_offset;

in vec4 in_position;
in vec3 in_normal;
in vec3 in_color;

out vec3 _normal;
out vec4 _position;
out vec3 _color;

void main()
{
    vec4 worldPos = in_position;
    worldPos.xyz += model_offset;

    _normal = in_normal;
    _position = worldPos;
    _color = in_color;
    gl_Position = matprojection * (matmodelview * worldPos);
}