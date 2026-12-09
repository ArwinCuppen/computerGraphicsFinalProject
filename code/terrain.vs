#version 130

uniform mat4 matmodelview;
uniform mat4 matprojection;
uniform vec3 model_offset;

in vec4 in_position;
in vec3 in_normal;
in vec3 in_color;

out vec4 _position;
out vec3 _normal;
out vec3 _color;

/* stuur positie normal en kleur door naar fragment shader */
void main()
{
    vec4 worldPos = vec4(in_position.xyz + model_offset, 1.0);
    _position = worldPos;
    _normal = in_normal;
    _color = in_color;

    gl_Position = matprojection * (matmodelview * worldPos);
}