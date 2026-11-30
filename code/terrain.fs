#version 130

out vec4 fragcolor;

in vec3 _normal;
in vec4 _position;

uniform vec3 light_position;
uniform vec3 light_intensity;
uniform vec3 object_color;
uniform int is_unlit;

void main()
{
    if (is_unlit == 1)
    {
        fragcolor = vec4(object_color, 1.0);
        return;
    }

    vec3 N = normalize(_normal);
    vec3 L = normalize(light_position - _position.xyz);
    float diff = max(dot(N, L), 0.0);

    vec3 lighting = light_intensity * (0.35 + 0.65 * diff);
    fragcolor = vec4(object_color * lighting, 1.0);
}