#version 130

out vec4 fragcolor;

in vec4 _position;

uniform vec3 camera_position;
uniform vec3 light_position;
uniform vec3 light_intensity;
uniform vec3 sky_color;
uniform float time;

void main()
{
    vec2 p = _position.xy;

    // 4 overlapping animated ripple octaves flowing downstream (+X)
    float dx = 0.0;
    float dy = 0.0;

    dx += 0.045 * cos(p.x * 0.45 - time * 2.6 + p.y * 0.30);
    dy += 0.035 * cos(p.x * 0.45 - time * 2.6 + p.y * 0.30);

    dx += 0.030 * cos(p.x * 0.95 - time * 3.4 - p.y * 0.65);
    dy -= 0.028 * cos(p.x * 0.95 - time * 3.4 - p.y * 0.65);

    dx += 0.020 * sin(p.x * 1.85 - time * 4.2 + p.y * 1.40);
    dy += 0.022 * sin(p.x * 1.85 - time * 4.2 + p.y * 1.40);

    dx += 0.012 * cos(p.x * 3.40 - time * 5.1 - p.y * 2.90);
    dy -= 0.014 * cos(p.x * 3.40 - time * 5.1 - p.y * 2.90);

    vec3 N = normalize(vec3(-dx, -dy, 1.0));
    vec3 V = normalize(camera_position - _position.xyz);
    vec3 L = normalize(light_position - _position.xyz);

    // Ensure reflection ray always points upward above the water plane
    vec3 R = reflect(-V, N);
    R.z = abs(R.z);
    R = normalize(R);

    // 1. Reflected Sky Gradient
    vec3 horizonColor = mix(sky_color, vec3(0.82, 0.88, 0.94), 0.35) * light_intensity;
    vec3 zenithColor  = sky_color;
    vec3 reflectedEnv = mix(horizonColor, zenithColor, clamp(R.z * 1.8, 0.0, 1.0));

    // 2. Reflected Hills & Forest Treeline along low grazing reflection angles
    float treeLineHeight = 0.16 + 0.05 * sin(p.x * 0.05 + R.x * 3.0) + 0.03 * cos(p.x * 0.13);
    float bankReflectionMask = 1.0 - smoothstep(0.02, treeLineHeight, R.z);
    vec3 reflectedForestColor = vec3(0.08, 0.24, 0.09) * light_intensity;
    reflectedEnv = mix(reflectedEnv, reflectedForestColor, bankReflectionMask * 0.72);

    // 3. Fresnel Factor (more transparent straight down, mirror-like at grazing angles)
    float NdotV = clamp(dot(N, V), 0.0, 1.0);
    float fresnel = clamp(0.14 + 0.86 * pow(1.0 - NdotV, 4.0), 0.0, 1.0);

    // 4. Deep River Water Tint + Fresnel Reflection
    vec3 deepWaterColor = vec3(0.04, 0.19, 0.24) * light_intensity;
    vec3 waterSurface = mix(deepWaterColor, reflectedEnv, fresnel);

    // 5. Shimmering Sun Specular Trail on Ripples
    float sunAlign = max(dot(R, L), 0.0);
    float sunGlint = pow(sunAlign, 220.0) * 1.8 + pow(sunAlign, 28.0) * 0.22;
    waterSurface += vec3(1.0, 0.96, 0.84) * sunGlint * light_intensity;

    // 6. Atmospheric Horizon Fog (matches terrain.fs)
    float dist = length(camera_position - _position.xyz);
    float fogFactor = clamp((dist - 180.0) / 360.0, 0.0, 1.0);
    vec3 finalColor = mix(waterSurface, sky_color, fogFactor * fogFactor);

    // Translucent straight down (alpha ~0.64) so sandy riverbed shows through, opaque at distance/grazing angles
    float alpha = mix(0.64, 0.96, max(fresnel, fogFactor));

    fragcolor = vec4(clamp(finalColor, 0.0, 1.0), alpha);
}