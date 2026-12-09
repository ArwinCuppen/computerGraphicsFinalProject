// terrain.fs
#version 130

out vec4 fragcolor;

in vec4 _position;
in vec3 _normal;
in vec3 _color;

uniform vec3 camera_position;
uniform vec3 light_position;
uniform vec3 light_intensity;
uniform vec3 sky_color;

uniform int is_terrain;
uniform int is_unlit;
uniform int is_shadow;
uniform int use_vertex_color;
uniform vec3 object_color;

// bereken blinn phong cel licht schaduw en mist voor alle objecten 
void main()
{
    float dist = length(camera_position - _position.xyz);
    float fogFactor = clamp((dist - 240.0) / 520.0, 0.0, 1.0);

    // teken geprojecteerde grond schaduwen
    if (is_shadow == 1)
    {
        float sunHeightFade = clamp(light_position.z / 75.0, 0.0, 1.0);
        float alpha = _color.r * sunHeightFade * (1.0 - fogFactor * fogFactor);
        vec3 shadowTint = mix(vec3(0.05, 0.08, 0.14), sky_color * 0.25, 0.35);
        fragcolor = vec4(shadowTint, alpha);
        return;
    }

    if (is_unlit == 1)
    {
        vec3 baseUnlit = (use_vertex_color == 1) ? (_color * object_color) : object_color;
        fragcolor = vec4(baseUnlit, 1.0);
        return;
    }

    vec3 N = normalize(_normal);
    vec3 V = normalize(camera_position - _position.xyz);
    vec3 L = normalize(light_position - _position.xyz);
    vec3 H = normalize(L + V);

    vec3 albedo;
    float specStrength = 0.14;
    float shininess = 28.0;

    if (is_terrain == 1)
    {
        float height = _position.z;
        float slope = 1.0 - clamp(N.z, 0.0, 1.0);

        float patchNoise = 0.5 + 0.5 * sin(_position.x * 0.09) * cos(_position.y * 0.09);

        vec3 sandColor  = vec3(0.76, 0.67, 0.46);
        vec3 grassLow   = mix(vec3(0.14, 0.39, 0.12), vec3(0.19, 0.46, 0.14), patchNoise);
        vec3 grassHigh  = mix(vec3(0.22, 0.48, 0.15), vec3(0.29, 0.55, 0.18), patchNoise);
        vec3 rockColor  = vec3(0.41, 0.39, 0.37);

        float grassBlend = smoothstep(1.1, 4.2, height);
        float hillBlend  = smoothstep(10.0, 34.0, height);
        vec3 grassCol = mix(grassLow, grassHigh, hillBlend);

        albedo = mix(sandColor, grassCol, grassBlend);
        float rockMask = smoothstep(0.18, 0.44, slope);
        albedo = mix(albedo, rockColor, rockMask);
        specStrength = mix(0.10, 0.04, grassBlend);
    }
    else
    {
        albedo = (use_vertex_color == 1) ? (_color * object_color) : object_color;
        specStrength = 0.16;
    }

    float NdotL = dot(N, L);
    float rawDiff = max(NdotL, 0.0);
    float band1 = smoothstep(0.02, 0.14, rawDiff) * 0.34;
    float band2 = smoothstep(0.28, 0.42, rawDiff) * 0.36;
    float band3 = smoothstep(0.64, 0.78, rawDiff) * 0.30;
    float celDiff = band1 + band2 + band3;

    vec3 coolShadowTint = mix(vec3(0.16, 0.22, 0.32), sky_color * 0.62, 0.60);
    vec3 warmSunTint    = light_intensity * vec3(1.06, 1.01, 0.92);
    vec3 shading        = mix(coolShadowTint, warmSunTint, celDiff);

    vec3 extraLight = vec3(0.0);
    if (is_terrain == 0)
    {
        float backLight = pow(max(dot(-L, V), 0.0), 3.0) * (0.35 + 0.65 * max(light_position.z / 220.0, 0.0));
        extraLight += albedo * light_intensity * backLight * 0.55;

        float rim = pow(1.0 - max(dot(N, V), 0.0), 3.2) * smoothstep(-0.2, 0.5, NdotL);
        extraLight += mix(sky_color, light_intensity, 0.5) * rim * 0.24;
    }

    float rawSpec = pow(max(dot(N, H), 0.0), shininess) * specStrength * step(0.0, NdotL);
    float celSpec = smoothstep(0.03, 0.08, rawSpec) * 0.18;

    vec3 litColor = albedo * shading + extraLight + light_intensity * vec3(celSpec);
    vec3 finalColor = mix(litColor, sky_color, fogFactor * fogFactor);

    fragcolor = vec4(clamp(finalColor, 0.0, 1.0), 1.0);
}