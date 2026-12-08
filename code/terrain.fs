#version 130

out vec4 fragcolor;

in vec3 _normal;
in vec4 _position;
in vec3 _color;

uniform vec3 camera_position;
uniform vec3 light_position;
uniform vec3 light_intensity;
uniform vec3 object_color;
uniform vec3 sky_color;
uniform int is_unlit;
uniform int is_terrain;
uniform int use_vertex_color;

void main()
{
    if (is_unlit == 1)
    {
        fragcolor = vec4(object_color, 1.0);
        return;
    }

    vec3 N = normalize(_normal);
    vec3 L = normalize(light_position - _position.xyz);
    vec3 V = normalize(camera_position - _position.xyz);
    vec3 H = normalize(L + V);

    vec3 baseColor = (use_vertex_color == 1) ? (_color * object_color) : object_color;
    float specularStrength = 0.15;
    float shininess = 24.0;

    if (is_terrain == 1)
    {
        float h = _position.z;
        float flatness = clamp(N.z, 0.0, 1.0);

        vec3 riverbedSand = vec3(0.46, 0.41, 0.30);
        vec3 lushGrass    = vec3(0.16, 0.44, 0.11);
        vec3 hillGrass    = vec3(0.24, 0.52, 0.14);
        vec3 cliffRock    = vec3(0.42, 0.39, 0.35);

        float grassBlend = smoothstep(0.4, 2.4, h);
        vec3 grassTone = mix(lushGrass, hillGrass, smoothstep(5.0, 32.0, h));
        baseColor = mix(riverbedSand, grassTone, grassBlend);

        float rockBlend = (1.0 - smoothstep(0.68, 0.90, flatness)) * 0.65;
        baseColor = mix(baseColor, cliffRock, rockBlend);

        specularStrength = mix(0.35, 0.08, grassBlend);
    }

    // Low cool ambient so directional sunlight clearly illuminates the world
    float hemi = 0.5 + 0.5 * N.z;
    vec3 ambient = baseColor * mix(vec3(0.06, 0.08, 0.11), vec3(0.16, 0.19, 0.22), hemi) * light_intensity;

    // Strong directional sun diffuse
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = baseColor * diff * 1.35 * light_intensity;

    // Sun specular glint
    float spec = (diff > 0.0) ? pow(max(dot(N, H), 0.0), shininess) * specularStrength : 0.0;
    vec3 specular = vec3(1.0, 0.96, 0.85) * spec * light_intensity;

    vec3 litColor = ambient + diffuse + specular;

    // Atmospheric horizon fog
    float dist = length(camera_position - _position.xyz);
    float fogFactor = clamp((dist - 180.0) / 360.0, 0.0, 1.0);
    vec3 finalColor = mix(litColor, sky_color, fogFactor * fogFactor);

    fragcolor = vec4(clamp(finalColor, 0.0, 1.0), 1.0);
}