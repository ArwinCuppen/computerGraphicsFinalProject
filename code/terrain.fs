#version 130

out vec4 fragcolor;

in vec3 _normal;
in vec4 _position;

uniform vec3 light_position;
uniform vec3 light_intensity;
uniform int is_sun;

void main()
{
    if (is_sun == 1)
    {
        fragcolor = vec4(1.0, 0.95, 0.65, 1.0);
        return;
    }

    // Flat grass green with basic directional sun shading ready for later expansion
    vec3 grassColor = vec3(0.22, 0.58, 0.18);
    vec3 N = normalize(_normal);
    vec3 L = normalize(light_position - _position.xyz);
    float diff = max(dot(N, L), 0.0);

    vec3 lighting = light_intensity * (0.45 + 0.55 * diff);
    fragcolor = vec4(grassColor * lighting, 1.0);
}