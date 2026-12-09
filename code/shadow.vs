// shadow.vs
#version 130

uniform mat4 matlightspace;
uniform vec3 model_offset;

in vec4 in_position;

/* zet vertex om naar licht ruimte voor shadow map */
void main()
{
    vec4 worldPos = vec4(in_position.xyz + model_offset, 1.0);
    gl_Position = matlightspace * worldPos;
}